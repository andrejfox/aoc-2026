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

using namespace std;

unordered_map<string, pair<int, int>> known;
unordered_map<string, vector<tuple<string, int, int>>> off_by;
unordered_map<string, vector<pair<string, string>>> mirror;
unordered_map<string, pair<string, string>> between;

set<string> visited;

void find2(string str) {
    if (visited.find(str) != visited.end()) return;
    visited.emplace(str);
    if (known.find(str) != known.end()) return;

    auto oit = off_by.find(str);
    if (oit != off_by.end()) {
        for (int i = 0; i < oit->second.size(); i++) {
            tuple<string, int, int> cur = oit->second[i];

            find2(get<0>(cur));
            if (known.find(get<0>(cur)) == known.end()) continue;

            int x = known[get<0>(cur)].first + get<1>(cur);
            int y = known[get<0>(cur)].second + get<2>(cur);
            known.emplace(str, pair<int, int>{x, y});
        }
    }

    auto mit = mirror.find(str);
        if (mit != mirror.end()) {
            if (known.find(str) != known.end()) {
            visited.erase(str);
            return;
        }
        
        for (auto [key, other] : mit->second) {
            find2(key);
            find2(other);
            if (known.find(key) == known.end()) continue;
            if (known.find(other) == known.end()) continue;

            pair<int, int> got_key = known[key];
            pair<int, int> got_other = known[other];
            int dx = abs(got_key.first - got_other.first);
            int dy = abs(got_key.second - got_other.second);
            int x = got_key.first > got_other.first ? got_key.first + dx :  got_key.first - dx;
            int y = got_key.second > got_other.second ? got_key.second + dy :  got_key.second - dy;
            known.emplace(str, pair<int, int>{x, y});
        }
    }

    if (known.find(str) != known.end()) {
        visited.erase(str);
        return;
    }

    auto bit = between.find(str);
    if (bit == between.end()) {
        visited.erase(str);
        return;
    }
    pair<string, string> ids = bit->second;

    find2(ids.first);
    find2(ids.second);
    if (known.find(ids.first) == known.end()) {
        visited.erase(str);
        return;
    } else if (known.find(ids.second) == known.end()) {
        visited.erase(str);
        return;
    }

    pair<int, int> got_0 = known[ids.first];
    pair<int, int> got_1 = known[ids.second];
    int x = (max(got_0.first, got_1.first) -  min(got_0.first, got_1.first)) / 2 + min(got_0.first, got_1.first);
    int y = (max(got_0.second, got_1.second) - min(got_0.second, got_1.second)) / 2 + min(got_0.second, got_1.second);
    known.emplace(str, pair<int, int>{x, y});
    visited.erase(str);
}

int main() {
    fstream fin("input.txt");

    string buf;
    while(fin >> buf) {
        string key = buf;
        fin >> buf;
        fin >> buf;

        if (buf == "at") {
            fin >> buf;
            int coma_indx = buf.find(',');
            known.emplace(key, pair<int, int>{
                stoi(buf.substr(0, coma_indx)),
                stoi(buf.substr(coma_indx + 1, buf.length() - coma_indx))
            });
            continue;
        }

        if (buf == "between") {
            fin >> buf;
            string k1 = buf;
            fin >> buf;
            fin >> buf;
            string k2 = buf;
            between.emplace(key, pair<string, string>{
                k1,
                k2
            });

            mirror[k1].emplace_back(key, k2);
            mirror[k2].emplace_back(key, k1);

            continue;
        }

        int coma_indx = buf.find(',');

        int n1 = stoi(buf.substr(0, coma_indx));
        int n2 = stoi(buf.substr(coma_indx + 1, buf.length() - coma_indx));

        fin >> buf;
        fin >> buf;

        off_by[key].push_back({buf, n1, n2});
        off_by[buf].push_back({key, -n1, -n2});
    }

    find2("X");
    cout << "X exists: " << known.count("X") << endl;
    auto cords = known["X"];
    cout << cords.first << ',' << cords.second << endl;

    return 0;
}