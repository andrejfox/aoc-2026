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
class Node;

unordered_map<int, unique_ptr<Node>> node_map;

class Node {
public:
    int n;
    vector<Node*> nodes;

    Node(int n) : n(n) {
        nodes.reserve(4);
    }

    static Node* get_or_create(int n) {
        auto [it, _] = node_map.try_emplace(n, make_unique<Node>(n));
        return it->second.get();
    }

    void add_node(int target_n) {
        auto it = node_map.find(target_n);
        if (it == node_map.end()) {
            auto [it_ins, _] = node_map.emplace(target_n, make_unique<Node>(target_n));
            it = it_ins;
        }
        Node* np = it->second.get();
        this->nodes.push_back(np);
        np->nodes.push_back(this);
    }

    int path_to(int tn) {
        unordered_map<int, int> dist;
        queue<Node*> q;

        dist[this->n] = 0;
        q.push(this);

        while(!q.empty()) {
            Node* cur = q.front();
            if (cur->n == tn) return dist[cur->n];
            q.pop();

            for(auto next : cur->nodes) {
                if(dist.find(next->n) == dist.end()) {
                    dist[next->n] = dist[cur->n] + 1;
                    q.push(next);
                }
            }
        }

        return -1;
    }
};

bool checker(vector<int> lens, vector<pair<int, int>> cords, int x, int y) {
    for(int i = 0; i < lens.size(); i++) {
        if(lens[i] != abs(x - cords[i].first) + abs(y - cords[i].second)) return false;
    }

    return true;
}

int main() {
    fstream fin("input.txt");
    string line;
    while(fin >> line) {
        int sep_i = line.find('-');
        int n = stoi(line.substr(0, sep_i));
        Node* node = Node::get_or_create(n);

        line = line.substr(sep_i + 1, line.length() - sep_i - 1);

        for(int i = 0; i < 4; i++) {
            int sep_i = line.find(',');
            if (sep_i == line.npos) break;
            node->add_node(stoi(line.substr(0, sep_i)));
            line = line.substr(sep_i + 1, line.length() - sep_i - 1);
        }
        node->add_node(stoi(line));
    }

    vector<int> lens;
    lens.push_back(node_map[1].get()->path_to(2026));
    lens.push_back(node_map[2].get()->path_to(2026));
    lens.push_back(node_map[3].get()->path_to(2026));

    vector<pair<int, int>> cords;
    cords.emplace_back(47, 30);
    cords.emplace_back(29, 59);
    cords.emplace_back(56, 35);


    for(int x = 0; x < 1000; x++) {
        for(int y = 0; y < 1000; y++) {
            if (checker(lens, cords, x, y)) {
                cout << x << ',' << y << endl;
            }
        }
    }

    return 0;
}