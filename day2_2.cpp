#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

int char_id(char c) {
    switch (c) {
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
        default:
            return -1;
    }
}

int main() {
    fstream fin("input.txt");

    int sum = 0;
    int lc_id = 0;
    vector<int> data(6, 0);

    char c;
    int count = 0;
    while(fin >> c) {
        data[char_id(c)]++;
        count++;
    }

    for (;count > 0; count--) {
        if (data[lc_id] > 0) {
            sum += 6;
            data[lc_id]--;
            continue;
        }

        for (int i = 1; i < 6; i++) {
            int tid = (6 + (lc_id - i)) % 6;
            
            if (data[tid] <= 0) continue;

            if (tid > lc_id) {
                sum += tid - lc_id;
            } else {
                sum += 6 - (lc_id - tid);
            }

            lc_id = tid;
            data[lc_id]--;
            break;
        }
    }

    cout << sum << endl;

    return 0;
}