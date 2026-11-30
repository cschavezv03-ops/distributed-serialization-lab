#include <iostream>
#include <fstream>
#include "../generated/student.pb.h" 

int main(){
    Student student;
    std::ifstream input("student.bin", std::ios::binary);
    if(student.ParseFromIstream(&input)){
        std::cout << "Deserialization successful" << std::endl;
        std::cout << student.DebugString() << std::endl;
    };
    return 0;
}

/*

Compile

g++ -std=c++17 -Wall -Wextra \
    -Igenerated \
    src/decode.cpp generated/student.pb.cc \
    -o decode \
    $(pkg-config --cflags --libs protobuf)

*/