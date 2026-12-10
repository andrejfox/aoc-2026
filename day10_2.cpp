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

bool edge(string line) {
    for (char c : line) {
        if (c != '#') return false;
    }

    return true;
}

bool up_ok(vector<string>& reg, u_int8_t x, u_int8_t y) {
    if (x - 1 < 0) return false;
    return reg[x - 1][y] != '#';
}

bool down_ok(vector<string>& reg, u_int8_t x, u_int8_t y) {
    if (x + 1 >= reg.size()) return false;
    return reg[x + 1][y] != '#';
}

bool left_ok(vector<string>& reg, u_int8_t x, u_int8_t y) {
    if (y - 1 < 0) return false;
    return reg[x][y - 1] != '#';
}

bool right_ok(vector<string>& reg, u_int8_t x, u_int8_t y) {
    if (y + 1 >= reg[0].length()) return false;
    return reg[x][y + 1] != '#';
}

bool all_s(vector<string>& reg, vector<pair<u_int8_t, u_int8_t>> robots) {
    for (auto [x, y] : robots) {
        if (reg[x][y] != 'S') return false;
    }
    return true;
}

void up(vector<string>& reg, vector<pair<u_int8_t, u_int8_t>>& robots) {
    for (u_int8_t i = 0; i < robots.size(); i++) {
        auto [x, y] = robots[i];
        if (up_ok(reg, x, y)) robots[i] = {x - 1, y};
    }
}

void down(vector<string>& reg, vector<pair<u_int8_t, u_int8_t>>& robots) {
    for (u_int8_t i = 0; i < robots.size(); i++) {
        auto [x, y] = robots[i];
        if (down_ok(reg, x, y)) robots[i] = {x + 1, y};
    }
}

void left(vector<string>& reg, vector<pair<u_int8_t, u_int8_t>>& robots) {
    for (u_int8_t i = 0; i < robots.size(); i++) {
        auto [x, y] = robots[i];
        if (left_ok(reg, x, y)) robots[i] = {x, y - 1};
    }
}

void right(vector<string>& reg, vector<pair<u_int8_t, u_int8_t>>& robots) {
    for (u_int8_t i = 0; i < robots.size(); i++) {
        auto [x, y] = robots[i];
        if (right_ok(reg, x, y)) robots[i] = {x, y + 1};
    }
}

u_int16_t bfs_r_to_s(vector<string>& reg, vector<pair<u_int8_t, u_int8_t>> cords) {
    u_int16_t mx = 0;
    for (auto [x, y] : cords) {
        queue<tuple<u_int8_t, u_int8_t, u_int8_t>> q;
        vector<vector<bool>> visited(reg.size(), vector<bool>(reg[0].length(), false));
        visited[x][y] = true;
        q.emplace(x, y, 0);

        while(!q.empty()) {
            auto [cx, cy, traversed] = q.front();
            q.pop();

            if (reg[cx][cy] == 'S') {
                if (mx < traversed) mx = traversed;
                break;
            }

            if (up_ok(reg, cx, cy) && !visited[cx - 1][cy]) {
                visited[cx - 1][cy] = true;
                q.emplace(cx - 1, cy, traversed + 1);
            }
            if (down_ok(reg, cx, cy) && !visited[cx + 1][cy]) {
                visited[cx + 1][cy] = true;
                q.emplace(cx + 1, cy, traversed + 1);
            }
            if (left_ok(reg, cx, cy) && !visited[cx][cy - 1]) {
                visited[cx][cy - 1] = true;
                q.emplace(cx, cy - 1, traversed + 1);
            }
            if (right_ok(reg, cx, cy) && !visited[cx][cy + 1]) {
                visited[cx][cy + 1] = true;
                q.emplace(cx, cy + 1, traversed + 1);
            }
        }
    }

    return mx;
}

class Item {
public:
    u_int16_t priority;
    u_int16_t travel;
    vector<pair<u_int8_t, u_int8_t>> cords;

    Item(u_int16_t p, u_int16_t t, vector<pair<u_int8_t, u_int8_t>> c) : priority(p), travel(t), cords(move(c)) {}

    bool operator>(const Item& other) const {
        return priority > other.priority;
    }
};

int A(vector<string>& reg, vector<pair<u_int8_t, u_int8_t>> robots) {
    priority_queue<Item, std::vector<Item>, std::greater<Item>> q;
    set<vector<pair<u_int8_t, u_int8_t>>> been_at;

    u_int16_t h_start = bfs_r_to_s(reg, robots);
    q.emplace(h_start, 0, move(robots));

    while(!q.empty()) {
        auto item = q.top();
        auto vec = item.cords;
        auto traversed = item.travel;
        been_at.emplace(q.top().cords);
        q.pop();

        if (been_at.insert(vec).second) continue;
        if (all_s(reg, vec)) return traversed;

        auto copy = vec;
        up(reg, copy);
        if (!been_at.count(copy)) {
            q.emplace(bfs_r_to_s(reg, copy) + (traversed + 1), traversed + 1, copy);
        }

        copy = vec;
        down(reg, copy);
        if (!been_at.count(copy)) {
            q.emplace(bfs_r_to_s(reg, copy) + (traversed + 1), traversed + 1, copy);
        }

        copy = vec;
        left(reg, copy);
        if (!been_at.count(copy)) {
            q.emplace(bfs_r_to_s(reg, copy) + (traversed + 1), traversed + 1, copy);
        }

        copy = vec;
        right(reg, copy);
        if (!been_at.count(copy)) {
            q.emplace(bfs_r_to_s(reg, copy) + (traversed + 1), traversed + 1, copy);
        }
    }

    return -1;
}

vector<pair<u_int8_t, u_int8_t>> find_mchine(vector<string>& reg) {
    vector<pair<u_int8_t, u_int8_t>> ret;
    for (u_int8_t x = 0; x < reg.size(); x++) {
        for (u_int8_t y = 0; y < reg[0].length(); y++) {
            if (reg[x][y] == '@') ret.emplace_back(x, y);
        }
    }
    return ret;
}

int main() {
    fstream fin("input.txt");

    vector<vector<string>> regions;
    string line;
    while(fin >> line) {
        vector<string> region;
        region.push_back(move(line));
        fin >> line;

        while (!edge(line)) {
            region.push_back(move(line));
            fin >> line;
        }

        region.push_back(move(line));
        regions.push_back(move(region));
    }

    long product = 1;
    for (auto reg : regions) {
        auto cords = find_mchine(reg);
        product *= A(reg, cords);
    }

    cout << product << endl;

    return 0;
}