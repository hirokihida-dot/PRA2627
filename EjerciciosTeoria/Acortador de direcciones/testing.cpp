#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include "Hash.h"


void load_url(){
    std::ifstream fin;
    std::string line;
    char *tok;
    fin.open("url.txt");
    while(getline(fin, line)){
        tok = strtok(&line[0], ".");
        tok = strtok(NULL, ".");
        std::cout << tok << std::endl;
    }   
}

std::string randomString(int length) {
    std::string str = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    std::string result = "";
    for (int i = 0; i < length; i++) {
        result += str[rand() % str.length()];
    }
    return result;
}




int main(void){
    srand(time(NULL));
    int length = 7;
    load_url();
    std::string result = randomString(length);
    std::cout << result << std::endl;
    Hash table;
    table.insertar(result, "http://www.youtube.com");
    std::cout << "buscar(" << result << "): " << table.buscar(result) << std::endl;
    std::cout << "buscar(0000000): " << table.buscar("0000000") << std::endl;
    return 0;
}
