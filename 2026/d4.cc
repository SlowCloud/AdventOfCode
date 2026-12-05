
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

bool fit (const std::string& line, const size_t padding) {
    std::string target = std::string(padding, '?');
    for(int i=0;i<line.size();i++) {
        int ii = i % line.size();
        int idx = i % padding;
        if(idx >= target.size()) continue;
        if(line.at(ii) == '?') continue;
        if(target.at(idx) == '?') {
            target.at(idx) = line.at(ii);
            continue;
        } else {
            if(line.at(ii) == target.at(idx)) continue;
            return false;
        }
    }
    return true;
}

size_t calc(const std::string& str) {
    for(int padding=1;padding<=str.size();padding++) {
        if(fit(str, padding)) {
            return padding;
        }
    }
    // panic
    return INTMAX_MIN;
}

int main(int argc, char** argv) {
    std::fstream fs("d4.txt");
    // std::stringstream fs("o??v???y");
    size_t res = 0;
    std::vector<std::string> v;
    while(!fs.eof()) {
        std::string now; fs>>now;
        if(now.empty()) break;
        v.push_back(std::move(now));
    }
    {
        // part 1
        size_t res = 0;
        for(const auto& s : v) {
            res += calc(s);
        }
        std::cout << res << std::endl;
    }
    {
        // part 2
        size_t res = 0;
        std::string line;
        for(const auto& s : v) {
            line += s;
        }
        res = calc(line);
        std::cout << res << std::endl;
    }
}
