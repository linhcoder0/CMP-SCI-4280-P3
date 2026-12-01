#include <iostream>
#include <fstream>
#include <string>
#include "parser.h"
using namespace std;

#include "scanner.h" // void testScanner(istream& input);

int main(int argc, char* argv[]) {
        if(argc == 1) { //stdin
            Node* root = parser(cin);
            testTree(root);
        }

        else if (argc == 2) { // ./P1 (filename)
            string filename = string(argv[1]) + ".fs26s2"; // ./P1 (filename)
            ifstream file(filename);

            if(!file.is_open()) {
                cerr << "LEXICAL ERROR: File cannot be opened." << endl;
                return 1;
            }

            Node* root = parser(file);
            testTree(root);

            file.close();
        }

        else {
            cerr << "LEXICAL ERROR: Invalid number of arguments." << endl;
            return 1;
        }

        return 0;
}
