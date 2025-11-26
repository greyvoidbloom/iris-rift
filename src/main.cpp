#include <iostream>
#include <fstream>
#include <vector>
#include "tokenizer.h"
#include "cpu.h"
#include "mem.h"
//boiler plate
int main(){
    Cpu cpu("/proc/stat");
    Ram ram("/proc/meminfo");
    while (true){
        double cpu_usage = cpu.read_usage(500);
        double ram_usage = ram.get_mem_usage();

        std::cout<<"Cpu: "<<cpu_usage<<" Ram: "<<ram_usage<<"\n";
    }
    //std::vector<std::string> cpu_tokens = tokenize(myText,' ');
    //CpuData cpu_data = parse_cpu_tokens(cpu_tokens);
    //std::cout << "idle time: "<< cpu_data.idle << "\n";
    

    //std::cout << myText;
}
