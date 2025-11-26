#pragma once
#include <fstream>
#include <vector>
#include <iostream>
struct MemData{
    long long memTotalkB, memFreekB, memAvailkB;
};
class Ram{
    private:
        std:: string mem_path;
    public:
        Ram(const std::string& mem_path);
        std::string get_mem_info();
        MemData parse_mem_tokens(const std::vector<std::string>& memtokens);
        double get_mem_usage();
};