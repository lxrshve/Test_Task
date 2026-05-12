#include <gtest/gtest.h>
#include <vector>
#include <string>
#include <filesystem>
#include <fstream>
#include <algorithm>
#include <random>

#include "base_class.h"
#include "lenta.h"
#include "sort.h" 

class TapeSortTest : public ::testing::Test {
protected:
    std::string tmp_dir = "tmp"; 
    std::string in_file = "in.bin";
    std::string out_file = "out.bin";
    std::string config_file = "test_config.txt";

    void SetUp() override {
        std::filesystem::create_directories(tmp_dir);
        std::ofstream cfg(tmp_dir + "/" + config_file);
        cfg << "0\n0\n0\n0\n";
    }

    void TearDown() override {
        std::filesystem::remove_all(tmp_dir);
    }

    std::vector<int32_t> RunSortAndGetResult(const std::vector<int32_t>& input_data, int32_t memory_limit_M) {
        std::ofstream f_in(tmp_dir + "/" + in_file, std::ios::binary);
        for (int32_t num : input_data) {
            f_in.write(reinterpret_cast<const char*>(&num), sizeof(num));
        }
        f_in.close();

        std::ofstream f_out(tmp_dir + "/" + out_file, std::ios::binary);
        f_out.close();
        Lenta in_tape(in_file, tmp_dir, tmp_dir + "/" + config_file);
        Lenta out_tape(out_file, tmp_dir, tmp_dir + "/" + config_file);

        auto create_tape = [&](std::string name, std::string dir) {
            return std::make_unique<Lenta>(name, dir, dir + "/" + config_file);
        };

        Sort sorter(&in_tape, &out_tape, input_data.size(), memory_limit_M, config_file, tmp_dir, create_tape);
        sorter.merge_sort();

        out_tape.InStart();
        std::vector<int32_t> result;
        while (!out_tape.IsEnd()) {
            auto val = out_tape.Read();
            if (!val.has_value()) break;
            result.push_back(val.value());
            out_tape.Right();
        }

        return result;
    }
};

TEST_F(TapeSortTest, LentaBasicReadWrite) {
    Lenta tape("direct.bin", tmp_dir, tmp_dir + "/" + config_file);
    
    tape.Write(10); tape.Right();
    tape.Write(20); tape.Right();
    tape.Write(30); tape.Right();

    tape.InStart();
    ASSERT_FALSE(tape.IsEnd());
    EXPECT_EQ(tape.Read().value_or(0), 10);
    
    tape.Right();
    EXPECT_EQ(tape.Read().value_or(0), 20);
}

TEST_F(TapeSortTest, SortEmptyFile) {
    auto result = RunSortAndGetResult({}, 1024);
    EXPECT_TRUE(result.empty());
}

TEST_F(TapeSortTest, SortAlreadySorted) {
    std::vector<int32_t> input = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    auto result = RunSortAndGetResult(input, 16);
    EXPECT_EQ(result, input); 
}

TEST_F(TapeSortTest, SortReverse) {
    std::vector<int32_t> input = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    std::vector<int32_t> expected = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    auto result = RunSortAndGetResult(input, 12);
    EXPECT_EQ(result, expected);
}

TEST_F(TapeSortTest, SortDuplicates) {
    std::vector<int32_t> input = {42, 42, 42, 42, 42, 42};
    auto result = RunSortAndGetResult(input, 8);
    EXPECT_EQ(result, input);
}

TEST_F(TapeSortTest, SortCascadeMerge) {
    std::vector<int32_t> input(100);
    std::mt19937 gen(1337); 
    std::uniform_int_distribution<int32_t> dist(-1000, 1000);
    for (int& x : input) x = dist(gen);
    
    std::vector<int32_t> expected = input;
    std::sort(expected.begin(), expected.end());

    auto result = RunSortAndGetResult(input, 8);
    EXPECT_EQ(result, expected);
}