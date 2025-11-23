#include <iostream>
#include <fstream>
#include <vector>
#include "tokenizer.h"
#include "cpu.h"
//boiler plate
int main(){
    Cpu cpu("/proc/stat");
    while (true){
        cpu.monitor(500);
    }
    //std::vector<std::string> cpu_tokens = tokenize(myText,' ');
    //CpuData cpu_data = parse_cpu_tokens(cpu_tokens);
    //std::cout << "idle time: "<< cpu_data.idle << "\n";
    

    //std::cout << myText;
}
