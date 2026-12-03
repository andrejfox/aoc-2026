#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

bool in_bound(int x, int max) {
    return 0 <= x && x < max;
}

int sq_ditect(vector<string> map, int x, int y) {
    int max = map[0].size();

    int count = 0;
    for(int i = 1; i < min(max - x, max - y); i++) {
        if (map[x + i][y + i] != '#') continue;
        if (map[x + i][y] != '#') continue;
        if (map[x][y + i] != '#') continue;

        count++;
    }

    return count;
}

int sq_ditect_dig(vector<string> map, int x, int y) {
    int max = map[0].size();
    int count = 0;

    for(int i = 3; i <= max; i += 2) {
        if (!in_bound(x + i - 1, max)) continue;
        if (!in_bound(y - i / 2, max)) continue;
        if (!in_bound(y + i / 2, max)) continue;

        if (map[x + i - 1][y] != '#') continue;
        if (map[x + i / 2][y - i / 2] != '#') continue;
        if (map[x + i / 2][y + i / 2] != '#') continue;
        
        count++;
    }

    for(int i = 4; i <= max; i++) {
        for(int o = 1; o < i / 2; o++) {
            int y_ = y - o;
            if (!in_bound(y_, max)) continue;

            if (!in_bound(y_ + (i - 1) - o, max)) continue;
            if (!in_bound(x + i - 1, max)) continue;
            if (map[x + i - 1][y_ + (i - 1) - o] != '#') continue;

            if (map[x + i - 1 - o][y_] != '#') continue;

            if (!in_bound(y_ + (i - 1), max)) continue;
            if (map[x + o][y_ + (i - 1)] != '#') continue;

            count++;
        }

        for(int o = 1; o < i / 2; o++) {
            int y_ = y + o;
            if (!in_bound(y_, max)) continue;

            if (!in_bound(y_ - (i - 1) + o, max)) continue;
            if (!in_bound(x + i - 1, max)) continue;
            if (map[x + i - 1][y_ - (i - 1) + o] != '#') continue;

            if (map[x + (i - 1) - o][y_] != '#') continue;

            if (!in_bound(y_ - (i - 1), max)) continue;
            if (map[x + o][y_ - (i - 1)] != '#') continue;

            count++;
        }
    }

    return count;
}

int main() {
    fstream fin("input.txt");

    string line;
    vector<string> map;
    while(fin >> line) {
        map.emplace_back(line);
    }

    int count = 0;
    for (int i = 0; i < map.size(); i++) {
        for (int j = 0; j < map[i].size(); j++) {
            if (map[i][j] == '.') continue;
            count += sq_ditect(map, i, j);
            count += sq_ditect_dig(map, i, j);
        }
    }

    cout << count << endl;

    return 0;
}