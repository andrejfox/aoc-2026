#include <functional>
#include <iostream>
#include <fstream>
#include <random>
#include <set>
#include<map>
#include <vector>
#include <cmath>
#include <algorithm>
#include <ranges>

using namespace std;

class Node;

int append(int n, int a) {
    return n * 10 + a;
}

int multiply(int n, int a) {
    return n * a;
}

int devide(int n, int a) {
    return n / a;
}

int replace(int n, int a, int b) {
    string str_n = to_string(n);

    for(int i = 0; i < str_n.length(); i++) {
        if (str_n[i] - '0' == a) {
            str_n[i] = b + '0';
        }
    }
    return stoi(str_n);
}

int oct(int n) {
    int res = 0;
    int place = 1;
    while (n > 0) {
        res += (n & 7) * place;
        place *= 10;
        n >>= 3;
    }
    return res;
}

int bksp(int n) {
    return n / 10;
}


vector<function<int(int)>> funs;
map<pair<int, int>, Node*> nodes;

class Node {
public:
    int n;
    int fun_i;
    Node* parent;
    vector<Node*> children;

    Node(int n, int fun_i = 0, Node* parent = nullptr)
        : n(n),
          fun_i(fun_i),
          parent(parent),
          children(funs.size()) {}

    void build() {
        for (int i = 0; i < children.size(); i++) {
            nodes[{0, i}] = this;
        }
        rec_build(this);
    }

    void rec_build(Node* node) {
        for(int i = 0; i < node->children.size(); i++) {
            int new_n = funs[i](node->n);
            if (new_n >= 10000) continue;
            if (nodes.find(pair<int, int>{new_n, i}) != nodes.end()) continue;
            node->children[i] = new Node(new_n, i);
            nodes[{new_n, i}] = node->children[i];
            rec_build(node->children[i]);
        }
    }
};

int main() {
    fstream fin("input.txt");

    string line;
    while(fin >> line) {
        line = line.substr(1, line.length() - 2);

        if (line.length() == 1) {
            funs.push_back([a = std::stoi(line.substr(0))](int n) { return append(n, a); });
            continue;
        }

        switch (line[0]) {
            case '*': funs.push_back([a = std::stoi(line.substr(1))](int n) { return multiply(n, a); }); continue;
            case '/': funs.push_back([a = std::stoi(line.substr(1))](int n) { return devide(n, a); });   continue;
        }

        if (line == "oct") {
            funs.push_back([](int n) { return oct(n); });
            continue;
        }

        if (line == "bksp") {
            funs.push_back([](int n) { return bksp(n); });
            continue;
        }
        
        funs.push_back([a = std::stoi(line.substr(0)), b = std::stoi(line.substr(3))]
        (int n) { return replace(n, a, b); });
    }

    Node tree(0);
    tree.build();
    set<int> unique_keys;
    for (auto [key, _] : nodes) {
        unique_keys.emplace(key.first);
    }

    int sum = 0;
    for(int n : unique_keys) {
        sum += n;
    }

    cout << sum << endl;

    return 0;
}