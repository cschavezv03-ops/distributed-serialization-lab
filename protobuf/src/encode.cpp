#include <iostream>
#include <fstream>
#include "../generated/student.pb.h"    // Generated class by Protobuf

int main(){
    Student student;

    student.set_id(1);
    student.set_name("Ana");
    student.set_grade(9.5);
    student.set_active(true);

    std::ofstream output("student.bin", std::ios::binary);

    if(student.SerializeToOstream(&output)){
        std::cout << "Successful serialization: "<<std::endl;
        std::cout << student.DebugString() << std::endl;
    }
    return 0;
}

/*

Compile

g++ -std=c++17 -Wall -Wextra \
    -Igenerated \
    src/encode.cpp generated/student.pb.cc \
    -o encode \
    $(pkg-config --cflags --libs protobuf)

*/