#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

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
        }
    }

    cout << count << endl;

    return 0;
}