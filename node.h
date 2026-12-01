#ifndef NODE_H
#define NODE_H

#include <string>
#include <vector>
using namespace std;

struct Node {
    string label;           // name of grammar symbol
    string value;           // tk
    vector<Node*> children; // child nodes
};

#endif