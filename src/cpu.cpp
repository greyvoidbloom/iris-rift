#include "cpu.h"
#include "tokenizer.h"

Cpu::Cpu(const std::string& cpu_path) : cpu_path(cpu_path){
    std::ifstream cpuFile(cpu_path);
    std::string err_msg = "Failed to open "+cpu_path;
    if(!cpuFile.is_open()) throw std::runtime_error(err_msg);
    //std::cout << "File read successfully ..\n";
}
Cpu::~Cpu(){}
//change tokens to fit in the CPUDATA struct
CpuData Cpu::parse_cpu_tokens(const std::vector<std::string>& tokens){
    CpuData data{};
    if (tokens.size() < 9){
        throw std::runtime_error("Not enough Cpu Tokens!");
    }
    data.user = std::stoll(tokens[1]);
    data.nice = std::stoll(tokens[2]);
    data.system = std::stoll(tokens[3]);
    data.idle = std::stoll(tokens[4]);
    data.iowait = std::stoll(tokens[5]);
    data.irq = std::stoll(tokens[6]);
    data.softirq = std::stoll(tokens[7]);
    data.steal = std::stoll(tokens[8]);

    return data;
}

// snapshot the cpu details
CpuData Cpu::snapshot_cpu(){
    std::ifstream CpuFile(cpu_path);
    std::string raw_cpu_data;
    getline(CpuFile,raw_cpu_data);
    std::vector<std::string> cpu_tokens = tokenize(raw_cpu_data,' ');
    CpuData current_data = parse_cpu_tokens(cpu_tokens);
    CpuFile.close();

    return current_data;
}
// calculate ratio
float Cpu::get_cpu_usage(const CpuData& cpu_data_initial,const CpuData& cpu_data_final){
    long long initial_idle = cpu_data_initial.idle + cpu_data_initial.iowait;
    long long final_idle = cpu_data_final.idle + cpu_data_final.iowait;

    long long initial_total = cpu_data_initial.user + cpu_data_initial.nice + cpu_data_initial.system + cpu_data_initial.idle + cpu_data_initial.iowait + cpu_data_initial.irq + cpu_data_initial.softirq + cpu_data_initial.steal;
    long long final_total = cpu_data_final.user + cpu_data_final.nice + cpu_data_final.system + cpu_data_final.idle + cpu_data_final.iowait + cpu_data_final.irq + cpu_data_final.softirq + cpu_data_final.steal;

    long long del_idle = final_idle - initial_idle;
    long long del_total = final_total - initial_total;

    return (float) (del_total - del_idle) / del_total;
}

// read usage loop
float Cpu::read_usage(){
    CpuData curr = snapshot_cpu();
    if(!has_last){
        last_snapshot = curr;
        has_last = true;
        return 0.0;
    }
    float usage = get_cpu_usage(last_snapshot,curr) * 100.0;
    last_snapshot = curr;
    return usage;
}
