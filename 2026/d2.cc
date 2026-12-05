#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <map>

const std::string pattern = "roygbv";
std::map<char, int> gen() {
    std::map<char, int> res;
    for(int i=0;i<pattern.size();i++) {
        // res[pattern[i]] = i;
        res[pattern[(i+1)%pattern.size()]] = i;
    }
    return res;
}
const std::map<char, int> pos = gen();

size_t calc(const std::string& waypoint) {
    size_t cnt = 1;
    bool first = true;
    for(char c : waypoint) {
        while(pattern[cnt % pattern.size()] != c) cnt++;
        cnt++;
    }
    cnt--;
    return cnt;
}

size_t calc2(const std::string& waypoint) {
    size_t cnt = 1;
    bool first = true;
    for(char c : waypoint) {
        char prev = pattern.at(cnt % pattern.size());
        if(pos.at(prev) < pos.at(c)) {
            size_t gap = pos.at(c) - pos.at(prev);
            cnt += gap + 1;
        } else {
            size_t gap = 6 - (pos.at(prev) - pos.at(c));
            cnt += gap + 1;
        }
    }
    cnt--;
    return cnt;
}

int main(int argc, char** argv) {
    std::fstream fs("d2.txt");

    std::string waypoint;
    fs >> waypoint;

    // 가장 먼 waypoint 찾기
    std::sort(waypoint.begin(), waypoint.end(), [&](char l, char r) -> bool {
        return pos.at(l) > pos.at(r);
    });

    std::cout << calc(waypoint) << std::endl;
    std::cout << calc2(waypoint) << std::endl;

}
