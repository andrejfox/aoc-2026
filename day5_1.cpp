#include <functional>
#include <iostream>
#include <fstream>
#include <set>
#include <vector>
#include <cmath>

using namespace std;

int append(int n, int a) {
    return n * 10 + a;
}

int multiply(int n, int a) {
    return n * a;
}

int devide(int n, int a) {
    return n / a;
}

int replace(int n, int a, int b) {
    string str_n = to_string(n);

    for(int i = 0; i < str_n.length(); i++) {
        if (str_n[i] - '0' == a) {
            str_n[i] = b + '0';
        }
    }
    return stoi(str_n);
}

int oct(int n) {
    int res = 0;
    for (int i = 0; i < sizeof(int) * 8 / 3; i+=3) {
        int digit = n & (7 << i);
        digit >>= i;
        res += pow(10, (i / 3)) * digit;
    }

    return res;
}

int bksp(int n) {
    return n / 10;
}

set<int> rec_to_depth(vector<function<int(int)>> funs, int n, int depth) {
    if (depth <= 0) return set<int> {n};
    set<int> ret;
    for(auto fun : funs) {
        ret.merge(rec_to_depth(funs, fun(n), depth - 1));
    }
    return ret;
}

int main() {
    fstream fin("input.txt");

    vector<function<int(int)>> funs;
    string line;
    while(fin >> line) {
        line = line.substr(1, line.length() - 2);

        if (line.length() == 1) {
            funs.push_back([a = std::stoi(line.substr(0))](int n) { return append(n, a); });
            continue;
        }

        switch (line[0]) {
            case '*': funs.push_back([a = std::stoi(line.substr(1))](int n) { return multiply(n, a); }); continue;
            case '/': funs.push_back([a = std::stoi(line.substr(1))](int n) { return devide(n, a); });   continue;
        }

        if (line == "oct") {
            funs.push_back([](int n) { return oct(n); });
            continue;
        }

        if (line == "bksp") {
            funs.push_back([](int n) { return bksp(n); });
            continue;
        }
        
        funs.push_back([a = std::stoi(line.substr(0)), b = std::stoi(line.substr(3))]
        (int n) { return replace(n, a, b); });
    }

    set<int> nums = rec_to_depth(funs, 0, 3);

    int sum = 0;
    for(int n : nums) {
        sum += n;
    }

    cout << sum << endl;

    return 0;
}