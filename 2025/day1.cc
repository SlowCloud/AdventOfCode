#include <cerrno>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <ostream>
#include <string.h>
#include <string>

using namespace std;

int main(int argc, char** argv) {

    std::ifstream fs("day1.txt");

    int16_t prev = 50;
    int16_t now = 50;
    int16_t res = 0;

    std::string line;

    while(std::getline(fs, line)) {
        char c = line[0];
        int32_t mv = std::stoi(line.substr(1));
        res += mv / 100; mv %= 100;

        mv *= c == 'L' ? -1 : 1;
        prev = now;
        now += mv;

        res += now >= 100;
        res += (now <= 0) && (prev != 0);

        now = (now + 100) % 100;
    }
    fs.close();

    std::cout << res;
}
