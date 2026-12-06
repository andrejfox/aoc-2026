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

using namespace std;
class Node;

unordered_map<int, unique_ptr<Node>> node_map;
set<Node*> visited;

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

    bool edge_node() {
        return this->nodes.size() < 4;
    }

    Node* midle_node() {
        for (auto& [_, node] : node_map) {
            if (node->edge_node()) visited.emplace(node.get());
        }

        Node* last;
        set<Node*> buf;
        int buf_size = 0;
        while(buf_size != 1) {
            buf.clear();
            for (Node* node : visited) {
                for (Node* n : node->nodes) {
                    if (visited.find(n) != visited.end()) continue; 
                    buf.emplace(n);
                    last = n;
                }
            }
            buf_size = buf.size();
            visited.merge(buf);
        }

        return last;
    }
};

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

    cout << node_map.begin()->second.get()->midle_node()->n << endl;

    return 0;
}