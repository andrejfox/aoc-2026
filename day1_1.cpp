#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

int main() {
    fstream fin("input.txt");

    map<int, int> data;
    while(!fin.eof()) {
        int id;
        fin >> id;

        if (data[id] == 0) {
            data[id] = 1;
        } else {
            data[id]++;
        }
    }

    vector<pair<int, int>> data_vec;

    for(auto [key, val] : data) {
        data_vec.insert(
            upper_bound(data_vec.begin(), 
            data_vec.end(), pair{val, key}), 
            pair{val, key}
        );
    }

    auto iter = data_vec.rbegin();
    cout << (*iter++).second * (*iter++).second * (*iter).second << endl;

    return 0;
}