#include "mem.h"
#include "tokenizer.h"
Ram::Ram(const std::string& mem_path):mem_path(mem_path){
    std::ifstream ramfile(mem_path);
    std::string err_msg = "Failed to open "+mem_path;
    if(!ramfile.is_open()) throw std::runtime_error(err_msg);
}
std::string Ram::get_mem_info(){
    std::ifstream ramfile(mem_path);
    std::string memdata;
    std::string line;
    for (int i = 0;i<3;i++){
        getline(ramfile,line);
        memdata+=line;
	}
    return memdata;
}
MemData Ram::parse_mem_tokens(const std::vector<std::string>& memtokens){
    MemData memdata{};
    if (memtokens.size() < 7){
        throw std::runtime_error("Not enough Memory Tokens!");
    }
    //tokens are in form of < memtotal;<something>;kbmemfree;<something>;kbmemavail;<something>,kb
    // TODO: Theres probably a better way to do this, but thats for future me to figure out

    memdata.memTotalkB = std::stoll(memtokens[1]);
    memdata.memFreekB = std::stoll(memtokens[3]);
    memdata.memAvailkB = std::stoll(memtokens[5]);
    return memdata;
}

double Ram::get_mem_usage(){
    std::string memory_data_raw = get_mem_info();
    std::vector<std::string> memtokens = tokenize(memory_data_raw,' ');
    MemData memory_data_processed = parse_mem_tokens(memtokens);
    long long used = memory_data_processed.memTotalkB - memory_data_processed.memAvailkB;
    return (double) used/memory_data_processed.memTotalkB * 100;
}

