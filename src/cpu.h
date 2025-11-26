#pragma once
#include <fstream>
#include <vector>
#include <iostream>
#include <chrono>
#include <thread>
// struct to store cpu data
struct CpuData{
    long long user, nice, system, idle, iowait, irq, softirq, steal;
};
class Cpu{
    private:
        std::string cpu_path;

        CpuData snapshot_cpu();
        CpuData parse_cpu_tokens(const std::vector<std::string>& tokens);
        double get_cpu_usage(const CpuData& cpu_data_initial,const CpuData& cpu_data_final);
    public:
        Cpu(const std::string& cpu_path);
        double read_usage(int interval_ms);
        ~Cpu();
};