#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

pair<string, int> trimed_ends(string str) {
    int n = str.length();
    int best = 0;

    for (int b = 1; b < n; b++) {
        if (str.substr(0, b) == str.substr(n - b, b)) best = b;
    }
    
    int p = n - best;
    return {str.substr(0, p), n % p};
}

int instr_count(string str) {
    string pat;
    pat += str[0];
    int pat_p = 0;
    for (int i = 1; i < str.length(); i++) {
        char c = str[i];
        char cp = pat[pat_p];

        if (c == cp) {
            pat_p = (pat.length() - 1) > pat_p ? pat_p + 1 : 0 ;
            continue;
        }

        auto corrected = trimed_ends(str.substr(0, i + 1));
        pat = corrected.first;
        pat_p = corrected.second;
    }

    return pat.length();
}

int rec_find_min(string str) {
    for (int i = 0; i < str.length(); i++) {
        if (str[i] == '?') {
            vector<int> res;

            res.emplace_back(rec_find_min(str.replace(i, 1, "r")));
            res.emplace_back(rec_find_min(str.replace(i, 1, "o")));
            res.emplace_back(rec_find_min(str.replace(i, 1, "y")));
            res.emplace_back(rec_find_min(str.replace(i, 1, "g")));
            res.emplace_back(rec_find_min(str.replace(i, 1, "b")));
            res.emplace_back(rec_find_min(str.replace(i, 1, "v")));

            sort(res.begin(), res.end());
            return res[0];
        }
    }

    return instr_count(str);
}

int main() {
    fstream fin("input.txt");

    string line;
    vector<string> lines;
    while(fin >> line) {
        lines.emplace_back(line);
    }

    int sum = 0;
    for (int i = 0; i < lines.size(); i++) {
        int res = rec_find_min(lines[i]);
        cout << res << endl;
        sum += res;
    }

    cout << sum << endl;

    return 0;
}