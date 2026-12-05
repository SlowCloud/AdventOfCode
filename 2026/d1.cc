#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <map>
#include <utility>
#include <vector>

int main(int argc, char** argv) {
    std::fstream fs("d1.txt");

    std::vector<int> v;
    while(!fs.eof()) {
        int n; fs >> n;
        v.push_back(n);
    }

    std::map<int, size_t> cnt;
    for(int n : v) {
        cnt[n]++;
    }
    std::vector<std::pair<int, size_t>> pairs(cnt.begin(), cnt.end());

    std::sort(pairs.begin(), pairs.end(), [](auto l, auto r) {
        return l.second > r.second;
    });
    {
        size_t res = 1;
        for(int i=0;i<3;i++) {
            res *= pairs.at(i).first;
        }
        std::cout << res << std::endl;
    }

    std::sort(pairs.begin(), pairs.end(), [](auto l, auto r) {
        return l.second < r.second;
    });
    {
        size_t res = 1;
        for(int i=0;i<3;i++) {
            res *= pairs.at(i).first;
        }
        std::cout << res << std::endl;
    }
}
