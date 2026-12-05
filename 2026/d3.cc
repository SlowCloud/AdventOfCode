
#include <cstddef>
#include <fstream>
#include <iostream>
#include <vector>

// clang .\d3.cc -o main.exe; ./main.exe

bool check(
    const std::vector<std::string>& board,
    const size_t size,
    const size_t x,
    const size_t y,
    const size_t offset = 0
) {
    return
        board.at(x).at(y + offset) == '#' &&
        board.at(x + offset).at(y + size) == '#' &&
        board.at(x + size - offset).at(y) == '#' &&
        board.at(x + size).at(y + size - offset) == '#';
}

int main(int argc, char** argv) {
    std::fstream fs("d3.txt");

    std::vector<std::string> board;
    while(!fs.eof()) {
        std::string now; fs >> now;
        board.push_back(now);
    }
    // remove last empty line
    if(board.back().empty()) board.pop_back();

    const size_t R = board.size();
    const size_t C = board.at(0).size();

    size_t res = 0;
    for(int i=0;i<R;i++) {
        for(int j=0;j<C;j++) {
            for(int size = 2; (size + i < R) && (size + j < C);size++) {
                for(int offset = 0; offset < size; offset++) {
                    res += check(board, size, i, j, offset);
                }
            }
        }
    }

    std::cout << res << std::endl;
}
