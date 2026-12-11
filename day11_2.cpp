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
#include <bits/stdc++.h>

using namespace std;

pair<long, long> mod(pair<long, long> iv, string v1, char op, string v2) {
    if (op == '+') {
        long c = v1 == "acc" ? stol(v2) : stol(v1);
        return {iv.first - c, iv.second - c};
    } else {
        if (v1 == "acc") {
            long c = stol(v2);
            return {iv.first + c, iv.second + c};
        } else {
            long c = stol(v1);
            return {c - iv.second, c - iv.first};
        }
    }
}

void merge(vector<pair<long, long>>& v) {
    sort(v.begin(), v.end());

    vector<pair<long, long>> res = {v[0]};
    for (int i = 1; i < (int)v.size(); i++) {
        if (v[i].first <= res.back().second + 1) {
            res.back().second = max(res.back().second, v[i].second);
        } else {
            res.push_back(v[i]);
        }
    }

    v = res;
}

int main() {
    fstream fin("input.txt");

    vector<string> lines;
    string line;
    while (getline(fin, line)) {
        if (!line.empty()) lines.push_back(line);
    }

    vector<pair<long, long>> candidates = {{2026, 2026}};
    for (auto it = lines.rbegin(); it != lines.rend(); it++) {
        stringstream ss(*it);
        string word;
        ss >> word >> word >> word;
        string v1 = word;
        ss >> word;
        char op = word[0];
        ss >> word;
        string v2 = word;

        if (ss >> word) {
            vector<pair<long, long>> hold;
            ss >> word >> word;
            char op2 = word[0];
            ss >> word;
            long cmp = stol(word);

            for (int i = 0; i < (int)candidates.size(); i++) {
                auto [l, r] = candidates[i];
                auto [il, ir] = mod({l, r}, v1, op, v2);

                if (op2 == '<') {
                    if (max(l, cmp) <= r) hold.push_back({max(l, cmp), r});
                    if (il <= min(ir, cmp - 1)) hold.push_back({il, min(ir, cmp - 1)});
                } else {
                    if (l <= min(r, cmp)) hold.push_back({l, min(r, cmp)});
                    if (max(il, cmp + 1) <= ir) hold.push_back({max(il, cmp + 1), ir});
                }
            }
            
            merge(hold);
            candidates = hold;
        } else {
            for (int i = 0; i < (int)candidates.size(); i++) {
                candidates[i] = mod(candidates[i], v1, op, v2);
            }
        }
    }

    long sum = 0;
    for (auto [l, r] : candidates) sum += (r - l + 1);
    cout << sum << endl;

    return 0;
}