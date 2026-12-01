#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include "staticSemantics.h"

using namespace std;

//store info about each variable
struct Variable {
    string name;
    bool used;
};

vector<Variable> STV; //symbol table for variables

//insert new variable into symbol table
void insert(string name) {
    for (int i = 0; i < STV.size(); i++) {
        //check variables already in stv
        if (STV[i].name == name) { //variable already exists in stv
            cout << "ERROR in P3: Variable " << name
                 << " already defined." << endl;
            exit(1); //exit program
        }
    }
    //add variable to stv and mark unused
    STV.push_back({name, false});
}

//check if variable already defined
bool verify(string name) {
    //search stv for variable
    for (int i = 0; i < STV.size(); i++) {
        if (STV[i].name == name) {
            STV[i].used = true; 
            return true; //variable found
        }
    }

    return false; //not found
}

void checkVars() { //check for variables that were defined but unused
    for (int i = 0; i < STV.size(); i++) {
        //go through every variable in stv
        if (!STV[i].used) {
            //print warning if variable unused
            cout << "WARNING in P3: Variable " << STV[i].name
                 << " defined but never used." << endl;
        }
    }
}

//get id from node's stored value
string getIdentifier(string value) {
    if (value.empty() || value[0] != 'x') { //ids always start with 'x'
        return "";
    }

    //get everything before first space
    //example: "x1 % 1" returns "x1"
    return value.substr(0, value.find(' '));
}

// traverse parse tree using preorder traversal
void traverse(Node* node) {
    if (node == nullptr) {
        return;
    }

    string name = getIdentifier(node->value);

    if (!name.empty()) {
        if (node->label == "vars") {
            insert(name);
        }
        else {
            if (!verify(name)) {
                cout << "ERROR in P3: Variable " << name
                     << " used before definition." << endl;
                exit(1);
            }
        }
    }

    for (int i = 0; i < node->children.size(); i++) {
        traverse(node->children[i]);
    }
}


void staticSemantics(Node* root) {
    STV.clear(); // start with empty symbol table
    traverse(root); 
    checkVars();
}