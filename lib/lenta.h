#pragma once
#include"base_class.h"
#include<string>
#include <filesystem>
#include <fstream>
#include<optional>
#include<cstdint>
#include <thread>
#include <chrono>
struct Config {
    int32_t delay_write;
    int32_t delay_read;
    int32_t delay_shift;
    int32_t delay_shift_all_lenta;
    Config() : delay_write(0), delay_read(0), delay_shift(0), delay_shift_all_lenta(0) {};
    Config(std::string config_file) {
        std::ifstream file(config_file);
        if(!file.is_open()) return;
        if (!(file >> delay_write)) throw std::runtime_error("Неверный формат конфигурационного файла");
        if (!(file >> delay_read)) throw std::runtime_error("Неверный формат конфигурационного файла");
        if (!(file >> delay_shift)) throw std::runtime_error("Неверный формат конфигурационного файла");
        if (!(file >> delay_shift_all_lenta)) throw std::runtime_error("Неверный формат конфигурационного файла");
    }
};

class Lenta : public Base {
private:
    std::string directory;
    std::string file;
    std::fstream open_file;
    uint64_t end_file;
    Config config;
    int64_t file_end;
    void Sleep(int32_t t)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(t));
    }
public:
    Lenta(std::string file_) : file(file_), directory("tmp"), config() {
        std::filesystem::create_directories(directory); 
        std::string full_path = directory + "/" + file; 
        open_file.open(full_path, std::ios::in | std::ios::out | std::ios::binary);
        if(!open_file.is_open()) 
        {
            std::ofstream f(full_path, std::ios::binary);
            f.close();
            open_file.open(full_path, std::ios::in | std::ios::out | std::ios::binary);
        }
        if(!open_file.is_open()) throw std::runtime_error("Невозможно открыть входной файл: " + file);
        open_file.seekg(0, std::ios::end);
        file_end = open_file.tellg();  
        open_file.seekg(0);
        open_file.seekp(0);
    }
    Lenta(std::string file_, std::string directory_, std::string config_file) : file(file_), directory(directory_), config(config_file) {
        std::filesystem::create_directories(directory); 
        std::string full_path = directory + "/" + file; 
        open_file.open(full_path, std::ios::in | std::ios::out | std::ios::binary);
        if(!open_file.is_open()) 
        {
            std::ofstream f(full_path, std::ios::binary);
            f.close();
            open_file.open(full_path, std::ios::in | std::ios::out | std::ios::binary);
        }
        if(!open_file.is_open()) throw std::runtime_error("Невозможно открыть входной файл: " + file);
        open_file.seekg(0, std::ios::end);
        file_end = open_file.tellg();  
        open_file.seekg(0);
        open_file.seekp(0);
    }
    ~Lenta() 
    {
       if(open_file.is_open()){
        open_file.close();
       } 
    }
    std::optional<int32_t> Read() override 
    {
        if(IsEnd()) return std::nullopt;
        int32_t n;
        int32_t current = open_file.tellg();
        open_file.read(reinterpret_cast<char*>(&n), sizeof(n));
        open_file.seekg(current);
        open_file.seekp(current);
        Sleep(config.delay_read);
        return n;
    }
    void Write(int32_t n) override
    {
        int32_t current = open_file.tellp();
        char buffer[sizeof(n)];
        open_file.write(reinterpret_cast<char*>(&n), sizeof(n));
        if (current + sizeof(n) > file_end) 
        {
            file_end = current + sizeof(n);
        }
        open_file.seekg(current);
        open_file.seekp(current);
        Sleep(config.delay_write);
    }    
    virtual void Right() override
    {
        int32_t pos = open_file.tellg();
        open_file.seekg(pos + sizeof(int32_t));
        open_file.seekp(pos + sizeof(int32_t));
        Sleep(config.delay_shift);
    }
    virtual void Left() override
    {
        int32_t pos = open_file.tellg();
        open_file.seekg(pos - sizeof(int32_t));
        open_file.seekp(pos - sizeof(int32_t));
        Sleep(config.delay_shift);
    }
    virtual void LeftN(int32_t n) override
    {
        int32_t pos = open_file.tellg();
        if(pos >= n * sizeof(int32_t)) {
            open_file.seekg(pos - n * sizeof(int32_t));
            open_file.seekp(pos - n * sizeof(int32_t));
            Sleep(config.delay_shift);
        } else {
            open_file.seekg(0);
            open_file.seekp(0);
        }
    }
    virtual void RightN(int32_t n) override
    {
        int32_t pos = open_file.tellg();
        open_file.seekg(0, std::ios::end);
        int32_t end = open_file.tellg();
        if(pos + n * sizeof(int32_t) <= end) {
            open_file.seekg(pos + n * sizeof(int32_t));
            open_file.seekp(pos + n * sizeof(int32_t));
            Sleep(config.delay_shift);
        } else {
            open_file.seekg(end);
            open_file.seekp(end);
        }
    }
    virtual void InStart() override {
        open_file.seekg(0);
        open_file.seekp(0);
        Sleep(config.delay_shift_all_lenta);
    }
    virtual void InEnd() override {
        open_file.seekg(0, std::ios::end);
        open_file.seekp(0, std::ios::end);
        Sleep(config.delay_shift_all_lenta);
    }
    bool IsEnd() override
    {
        return open_file.tellg() >= file_end;
    }
};