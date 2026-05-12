#include <iostream>
#include <string>
#include <filesystem>
#include <fstream>
#include <memory>

#include "base_class.h"
#include "lenta.h"
#include "sort.h"

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Слишком мало аргументов";
        return 1;
    }

    std::string input_file = argv[1];
    std::string output_file = argv[2];
    int32_t M = (argc > 3) ? std::stoi(argv[3]) : 1024 * 1024;
    std::string config_file = (argc > 4) ? argv[4] : "config.txt";
    std::ifstream config(config_file);
    if(!config.is_open())
    {
        config.close();
        std::ofstream c(config_file);
        c << "0\n0\n0\n0\n";
        c.close();
    }

    try {
        
        std::string work_dir = "lib";
        std::string tmp_dir = "lib/tmp";
        std::filesystem::create_directories(work_dir);
        std::filesystem::create_directories(tmp_dir);
        int32_t N = std::filesystem::file_size(work_dir + "/" + input_file) / 4;
        Lenta in_tape(input_file, work_dir, config_file);
        Lenta out_tape(output_file, work_dir, config_file);
        auto create_lenta = [&](std::string name, std::string dir) {
            return std::make_unique<Lenta>(name, dir, config_file);
        };

        Sort sorter(&in_tape, &out_tape, N, M, config_file, tmp_dir, create_lenta);
        sorter.merge_sort();

    } catch (const std::exception& e) {
        std::cerr << "Произошла ошибка: " << e.what() << "\n";
        return 1;
    }

    return 0;
}