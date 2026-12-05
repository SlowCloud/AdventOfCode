
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <iostream>
#include <optional>
#include <queue>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <vector>

// clang -std=c++20 -fsyntax-only .\d5.cc
// clang -std=c++20 .\d5.cc -o main.exe; .\main.exe

// [A]
std::optional<int> number(const std::string& s) {
    if(s.empty() || std::ranges::any_of(s, [](char c){return !std::isdigit(c);}))
        return std::nullopt;
    return std::stoi(s.substr());
}

// [*A]
std::optional<int> mul(const std::string& s) {
    if(s.at(0)!='*') return std::nullopt;
    return stoi(s.substr(1));
}

// [/A]
std::optional<int> div(const std::string& s) {
    if(s.at(0)!='/') return std::nullopt;
    return stoi(s.substr(1));
}

// [A->B]
std::optional<std::tuple<int, int>> convert(const std::string& s) {
  size_t idx = s.find('-');
  if (idx == std::string::npos) return std::nullopt;
  std::string left = s.substr(0, idx);
  std::string right = s.substr(idx + 2);
  return std::tuple{std::stoi(left), std::stoi(right)};
}

// [oct]
bool oct(const std::string& s) {
    return s.at(0)=='o';
}

// [bksp]
bool bksp(const std::string& s) {
    return s.at(0)=='b';
}

size_t process(size_t now, const std::string& token) {
    if(auto val = number(token); val.has_value()) {
        now = now * 10 + val.value();
        return now;
    }
    if(auto val = mul(token); val.has_value()) {
        now *= val.value();
        return now;
    }
    if(auto val = div(token); val.has_value()) {
        now /= val.value();
        return now;
    }
    if(auto val = convert(token); val.has_value()) {
        auto [l, r] = val.value();
        std::string tmp = std::to_string(now);
        for(char& c : tmp) {
            if(c == '0' + l) {
                c = '0' + r;
            }
        }
        return std::stoull(tmp);
    }
    if(oct(token)) {
        std::stack<size_t> st;
        while(now) {
            size_t tmp = now % 8;
            st.push(tmp);
            now /= 8;
        }
        now = 0;
        while(st.size()) {
            now = now * 10 + st.top();
            st.pop();
        }
        return now;
    }
    if(bksp(token)) {
        now /= 10;
        return now;
    }
    throw "panic";
}

int main(int argc, char** argv) {
    // d5.txt
    std::stringstream fs("[*5] [*6] [1] [oct] [0->8] [bksp] [7] [/3] [1->9]");
    // test
    // std::stringstream fs("[9] [*9] [/2] [1->9] [oct] [bksp]");

    std::vector<std::string> tokens;
    while(!fs.eof()) {
        std::string now; fs >> now;
        if(now.empty()) break;
        tokens.push_back(now.substr(1, now.size() - 2));
    }

    // part 1
    {
        std::set<size_t> setz;
        std::set<size_t> a, b, c;
        for(int i=0;i<tokens.size(); i++) {
            a.insert(process(0, tokens[i]));
        }
        for(int i=0;i<tokens.size(); i++) {
            for(size_t now : a) {
                b.insert(process(now, tokens[i]));
            }
        }
        for(int i=0;i<tokens.size(); i++) {
            for(size_t now : b) {
                c.insert(process(now, tokens[i]));
            }
        }
        // for(auto n : a) std::cout << n << ' '; std::cout << std::endl;
        // for(auto n : b) std::cout << n << ' '; std::cout << std::endl;
        // for(auto n : c) std::cout << n << ' '; std::cout << std::endl;
        setz.insert(a.begin(), a.end());
        setz.insert(b.begin(), b.end());
        setz.insert(c.begin(), c.end());

        size_t res = 0;
        for(size_t v : setz) res += v;

        std::cout << res << std::endl;
    }

    // part 2
    {
        bool vst[11'111] = {0,};
        vst[0] = 1;
        std::queue<size_t> q; q.push(0);
        while(q.size()) {
            size_t now = q.front(); q.pop();
            for(const auto& token : tokens) {
                size_t next = process(now, token);
                if(next >= 10000) continue;
                if(vst[next]) continue;
                vst[next] = 1;
                q.push(next);
            }
        }
        size_t res = 0;
        for(size_t i=0;i<11'111;i++) if(vst[i]) res += i;
        std::cout << res << std::endl;
    }
}
