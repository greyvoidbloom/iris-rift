#include "tokenizer.h"

//general tokenizer function ( to tokenize all system reads)
std::vector<std::string> tokenize(const std::string& input_buff, char delimiter){
    std::vector<std::string> tokens;
    std::string current;
    for (char c : input_buff){
        if (c == delimiter){
            if (!current.empty()){
                tokens.push_back(current);
                current.clear();
            }
        }
        else{current.push_back(c);}
    }
    if(!current.empty()){ tokens.push_back(current);}
    return tokens;
}