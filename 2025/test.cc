#include <cerrno>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string.h>
#include <string>
#include <vector>

using namespace std;

int main(int argc, char** argv) {

    std::ifstream fs(argv[1]);
    vector<string> input;
    std::string line;
    while(std::getline(fs, line)) {
        input.push_back(line);
    }
    fs.close();


    stringstream ss(input[0]);
    string token;
    while(getline(ss, token, ',')) {

    }




}
