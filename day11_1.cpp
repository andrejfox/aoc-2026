#include <climits>
#include <cstddef>
#include <functional>
#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <set>
#include <cmath>
#include <memory>
#include <tuple>
#include <queue>
#include <algorithm>
#include <stack>

using namespace std;

int main() {
    fstream fin("input.txt");

    vector<function<void(long&)>> funs;
    string line;
    fin >> line;
    while(fin >> line) {
        fin >> line;
        string v1 = line;
        fin >> line;
        char op = line[0];
        fin >> line;
        string v2 = line;

        fin >> line;
        if (line == "if") {
            fin >> line;
            fin >> line;
            char op2 = line[0];
            fin >> line;
            long comp = stol(line);

            if (op2 == '<') {
                if (v1 == "acc") {
                    if (op == '+') {
                        funs.emplace_back([v2, comp](long& n)-> void { if (n < comp) n += stol(v2); });
                    } else {
                        funs.emplace_back([v2, comp](long& n)-> void { if (n < comp) n -= stol(v2); });
                    }
                } else {
                    if (op == '+') {
                        funs.emplace_back([v1, comp](long& n)-> void { if (n < comp) n = stol(v1) + n; });
                    } else {
                        funs.emplace_back([v1, comp](long& n)-> void { if (n < comp) n = stol(v1) - n; });
                    }
                }
            } else {
                if (v1 == "acc") {
                    if (op == '+') {
                        funs.emplace_back([v2, comp](long& n)-> void { if (n > comp) n += stol(v2); });
                    } else {
                        funs.emplace_back([v2, comp](long& n)-> void { if (n > comp) n -= stol(v2); });
                    }
                } else {
                    if (op == '+') {
                        funs.emplace_back([v1, comp](long& n)-> void { if (n > comp) n = stol(v1) + n; });
                    } else {
                        funs.emplace_back([v1, comp](long& n)-> void { if (n > comp) n = stol(v1) - n; });
                    }
                }
            }

            fin >> line;
        } else {
            if (v1 == "acc") {
                if (op == '+') {
                    funs.emplace_back([v2](long& n)-> void { n += stol(v2); });
                } else {
                    funs.emplace_back([v2](long& n)-> void { n -= stol(v2); });
                }
            } else {
                if (op == '+') {
                    funs.emplace_back([v1](long& n)-> void { n = stol(v1) + n; });
                } else {
                    funs.emplace_back([v1](long& n)-> void { n = stol(v1) - n; });
                }
            }
        }
    }

    long n = 2026;
    for(auto fun : funs) fun(n);

    cout << n << endl;

    return 0;
}