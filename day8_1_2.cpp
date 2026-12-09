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

int main() {
    fstream fin("input.txt");

    string buf;
    string seed;
    long start;
    int len;

    fin >> seed >> seed;
    fin >> buf >> buf >> start;
    fin >> buf >> buf >> len;
    start += 1e14;

    deque<char> q;
    for(char c : seed) q.emplace_back(c);

    long smxlen = seed.length();
    long mxi = 1;
    while(start + len > smxlen) {
        smxlen += mxi;
        mxi++;
    }
    mxi--;

    for(long i = 0; i < mxi - 1; i++) {
        if (q.size() > mxi*2 - 1) break;
        for(long j = i; j >= 0; j--) q.emplace_back(q[j + i]);
    }

    int delta = (smxlen - mxi) - (start - 1);
    if (delta < 0) {
        delta = start - (smxlen - mxi);
        for(long i = 0; i < len; i++) {
            cout << q[mxi*2 - 1 - delta - i];
        }
    } else {
        for(int i = mxi - 3 + delta; i >= mxi - 2; i--) {
            cout << q[i];
        }

        for(long i = 0; i < len - (delta + 1); i++) {
            cout << q[mxi*2 - 2 - (start - (smxlen - mxi)) - i];
        }
    }
    cout << endl;

    return 0;
}