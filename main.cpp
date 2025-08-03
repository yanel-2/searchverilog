#include <cassert>
#include <chrono>
#include <iostream>
#include "read.h"
std::map<std::string,int> cons;
int main() {
    auto start = std::chrono::high_resolution_clock::now();
    cons["constant_signal"]=1;
    cons["KeyWire_0_2"]=0;

      // cons["compl_functionnandtoandfanout23"]=1;
    read read("c1908.v",cons);
    // read.print();
    read.t=0;
    // read.print();
    read.get_answer();
    read.print_key();
    // if (1==(1&0)) std::cout<<"Yes";
    std::cout<<read.V["newWire_67"]<<std::endl;
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "time " << duration.count() << " ms" << std::endl;
    return 0;
}