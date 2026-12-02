#include <iostream>
#include <fstream>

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

int travel(char c, char *last_c) {
    char lc = *last_c;
    int c_id = char_id(c);
    int lc_id = char_id(lc);

    if (c_id > lc_id) {
        *last_c = c;
        return c_id - lc_id;
    }

    *last_c = c;
    return 6 - (lc_id - c_id); 
}

int main() {
    fstream fin("input.txt");

    int sum = 0;
    char last_c = 'r';
    char c;

    while(fin >> c) {
        sum += travel(c, &last_c);
    }

    cout << sum << endl;

    return 0;
}