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
unordered_map<string, vector<pair<string, string>>> between;

set<string> visited;

void find2(string s) {
    queue<string> q;
    q.push(s);
    visited.emplace(s);
    int stuck = 0;

    while(!q.empty() && stuck <= q.size()) {
        string str = q.front();
        q.pop();

        if (known.find(str) != known.end()) continue;

        auto oit = off_by.find(str);
        if (oit != off_by.end()) {
            for (int i = 0; i < oit->second.size(); i++) {
                tuple<string, int, int> cur = oit->second[i];

                if (visited.emplace(get<0>(cur)).second) {
                    q.push(get<0>(cur));
                    stuck = 0;
                }
                if (known.find(get<0>(cur)) == known.end()) continue;

                int x = known[get<0>(cur)].first + get<1>(cur);
                int y = known[get<0>(cur)].second + get<2>(cur);
                known.emplace(str, pair<int, int>{x, y});
            }
        }

        auto mit = mirror.find(str);
            if (mit != mirror.end()) {
                if (known.find(str) != known.end()) {
                stuck = 0;
                continue;
            }

            for (auto [key, other] : mit->second) {
                if (visited.emplace(key).second) {
                    q.push(key);
                    stuck = 0;
                }
                if (visited.emplace(other).second) {
                    q.push(other);
                    stuck = 0;
                }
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
            stuck = 0;
            continue;
        }

        auto bit = between.find(str);
        if (bit != between.end()) {
            for (auto& ids : bit->second) {
                if (visited.emplace(ids.first).second) {
                    q.push(ids.first);
                    stuck = 0;
                }
                if (visited.emplace(ids.second).second) {
                    q.push(ids.second);
                    stuck = 0;
                }
                if (known.find(ids.first) == known.end()) continue;
                if (known.find(ids.second) == known.end()) continue;

                pair<int, int> got_0 = known[ids.first];
                pair<int, int> got_1 = known[ids.second];
                int x = (max(got_0.first, got_1.first) - min(got_0.first, got_1.first)) / 2 + min(got_0.first, got_1.first);
                int y = (max(got_0.second, got_1.second) - min(got_0.second, got_1.second)) / 2 + min(got_0.second, got_1.second);
                known.emplace(str, pair<int, int>{x, y});
            }
        }

        if (known.find(str) != known.end()) {
            stuck = 0;
        } else {
            q.push(str);
            stuck++;
        }
    }
}

void gauss() {
    vector<string> nodes;
    for (string node : visited) nodes.push_back(node);

    unordered_map<string, int> id;
    for(int i = 0; i < nodes.size(); i++) id[nodes[i]] = i;

    vector<vector<double>> matrix;
    for (auto [str, coords] : known) {
        if (visited.find(str) == visited.end()) continue;
        vector<double> line(id.size() + 2, 0.0);
        auto [x, y] = coords;
        line[id[str]] = 1.0; 
        line[id.size()] = x;
        line[id.size() + 1] = y;
        matrix.emplace_back(move(line));
    }
    for (auto [str, off_bys] : off_by) {
        if (visited.find(str) == visited.end()) continue;
        for (auto off_by : off_bys) {
            auto [s, dx, dy] = off_by;
            if (!id.count(s)) continue;
            vector<double> line(id.size() + 2, 0.0);
            line[id[str]] = 1.0;
            line[id[s]] = -1.0;
            line[id.size()] = dx;
            line[id.size() + 1] = dy;
            matrix.emplace_back(move(line));
        }
    }
    for (auto [str, borders] : between) {
        if (visited.find(str) == visited.end()) continue;
        for (auto border : borders) {
            auto [t1, t2] = border;
            if (!id.count(t1) || !id.count(t2)) continue;
            vector<double> line(id.size() + 2, 0.0);
            line[id[str]] = 2.0;
            line[id[t1]] = -1.0;
            line[id[t2]] = -1.0;
            matrix.emplace_back(move(line));
        }
    }

    int m = matrix.size();
    int n = id.size() + 2;
    int row = 0;
    for(int col = 0; col < n - 2 && row < m; col++) {
        int sel = -1;
        for(int i = row; i < m; i++) {
            if(fabs(matrix[i][col]) > 1e-9) {
                sel = i;
                break;
            }
        }

        if (sel == -1) continue;
        vector<double> hold = matrix[sel];
        matrix[sel] = matrix[row];
        matrix[row] = hold;
        double mult = 1 / matrix[row][col];
        for(int i = 0; i < n; i++) {
            matrix[row][i] *= mult;
        }
        for(int i = 0; i < m; i++) {
            if (i == row) continue;
            if (fabs(matrix[i][col]) < 1e-9) continue;

            mult = matrix[i][col];
            for (int j = 0; j < n; j++) {
                matrix[i][j] -= mult * matrix[row][j];
            }
        }
        row++;
    }

    for(int i = 0; i < m; i++) {
        if (fabs(matrix[i][id["X"]]) < 1e-9) continue;
        known["X"] = {(int)llround(matrix[i][n - 2]), (int)llround(matrix[i][n - 1])};
        break;
    }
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
            between[key].emplace_back(k1, k2);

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
    gauss();
    auto cords = known["X"];
    cout << cords.first << ',' << cords.second << endl;

    return 0;
}