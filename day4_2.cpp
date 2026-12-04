#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

int find_min(string str) {
    for (int i = 1; i < str.length(); i++) {
        string buf = str.substr(0, i);
        for (int j = 0; j < str.length(); j++) {
            char c = str[j];
            char ct = buf[j % i];
            if (c == ct) continue;
            if (c == '?') continue;
            if (ct == '?') {
                buf[j % i] = c;
                continue;
            }
            goto next_i;
        }

        return i;

        next_i:;
    }

    return str.length();
}

int main() {
    fstream fin("input.txt");

    string buff;
    string line;
    while(fin >> buff) {
        line += buff;
    }

    cout << find_min(line) << endl;

    return 0;
}