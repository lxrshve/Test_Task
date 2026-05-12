#include "base_class.h"
#include<string>
#include<vector>
#include <fstream>
#include<optional>
#include<queue>
#include<algorithm>
#include<cstdint>
#include<functional>
#include <memory>
#include <filesystem>  
class Sort {   
private:
    std::string directory;
    int32_t M;
    int32_t N;
    int32_t count_numbers_for_read;
    int32_t count_lent;
    Base* lenta_in; 
    Base* lenta_out;
    std::vector<std::unique_ptr<Base>> all_lenta;
    std::function<std::unique_ptr<Base>(std::string, std::string)> create_lenta;
    const int32_t MAX_OPEN_FILES = 30;
public:
    Sort(Base* lenta_in_, Base* lenta_out_, int32_t N_, int32_t M_, std::string config_file_, std::function<std::unique_ptr<Base>(std::string, std::string)> create_lenta_) 
    :  lenta_in(lenta_in_), lenta_out(lenta_out_), N(N_), M(M_), count_lent(0), directory("tmp"), create_lenta(create_lenta_) {
        count_numbers_for_read = M / 4;
    }
    Sort(Base* lenta_in_, Base* lenta_out_, int32_t N_, int32_t M_, std::string config_file_, std::string directory_, std::function<std::unique_ptr<Base>(std::string, std::string)> create_lenta_) 
    :   lenta_in(lenta_in_), lenta_out(lenta_out_), count_lent(0), N(N_), M(M_), directory(directory_), create_lenta(create_lenta_) {
        count_numbers_for_read = M / 4;
    }
    ~Sort() 
    {
        all_lenta.clear();
        for(int32_t i = 0; i < count_lent; ++i) {
            std::string name = "new_file_TZ" + std::to_string(i);
            std::filesystem::remove(directory + "/" + name);
        }
    }
private:
    std::vector<int32_t> ReadNumbers() 
    {
        std::vector<int32_t> v;
        int32_t count = 0;
        while(count < count_numbers_for_read && !lenta_in->IsEnd())
        {      
            std::optional<int32_t> n = lenta_in->Read();
            if(n == std::nullopt) break;
            v.push_back(n.value()); 
            lenta_in->Right();     
            count++;  
        }
        return v;
    }

    std::vector<int32_t> SortNumbers(std::vector<int32_t> v)
    {
        std::sort(v.begin(), v.end());
        return v;
    }

    void WriteNewLenta(const std::vector<int32_t>& v)
    { 
        if (v.empty()) return;
        count_lent++;
        std::string name = "new_file_TZ" + std::to_string(count_lent - 1);
        std::unique_ptr<Base> new_lenta = create_lenta(name, directory);
        for(int32_t i = 0; i < v.size(); ++i) {
            (new_lenta)->Write(v[i]);
            new_lenta->Right();
        }
        new_lenta->InStart();
        all_lenta.push_back(std::move(new_lenta));
    }
    std::optional<std::pair<int32_t, int32_t>> GetOneNumberInAllFile(int32_t number_files) {
        if(((all_lenta[number_files]) -> IsEnd())) return std::nullopt;
        std::optional<int32_t> n = all_lenta[number_files]->Read();
        all_lenta[number_files]->Right();
        if(n == std::nullopt) return std::nullopt;
        return std::make_optional<std::pair<int32_t, int32_t>>(std::pair<int32_t, int32_t>(n.value(), number_files));
    }
    void Merge(Base* lenta) {
        if (all_lenta.empty()) return;
        std::vector<int32_t> numbers;
        std::priority_queue<std::pair<int32_t, int32_t>, std::vector<std::pair<int32_t, int32_t>>, std::greater<std::pair<int32_t, int32_t>>> q;
        for(int i = 0; i < all_lenta.size(); ++i) {
            std::optional<int32_t> n = all_lenta[i]->Read();
            if(n == std::nullopt) throw std::runtime_error("Ошибка при чтении файла");
            q.push(std::pair<int32_t, int32_t>(n.value(), i));
            all_lenta[i]->Right();

        }
        while(!q.empty()) {
            int32_t num = q.top().first;
            int32_t num_file = q.top().second;
            lenta->Write(num);
            lenta-> Right();
            q.pop();
            std::optional<std::pair<int32_t, int32_t>> next = GetOneNumberInAllFile(num_file);
            if(next.has_value()) {
                q.push(next.value());
            }
        }
    }
public:
    void merge_sort()
    {
        lenta_in->InStart();
        while(!lenta_in->IsEnd()) {
            WriteNewLenta(SortNumbers(ReadNumbers()));
            if (all_lenta.size() >= MAX_OPEN_FILES) 
            {
                count_lent++;
                std::string merged_name = "new_file_TZ" + std::to_string(count_lent - 1);
                auto merged_lenta = create_lenta(merged_name, directory);
                Merge(merged_lenta.get());
                merged_lenta->InStart(); 
                all_lenta.clear();
                all_lenta.push_back(std::move(merged_lenta)); 

            }
        }
        if(!all_lenta.empty()) {
            Merge(lenta_out);
        }
    }
};  
