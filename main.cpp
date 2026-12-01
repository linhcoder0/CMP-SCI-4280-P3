#include <iostream>
#include <fstream>
#include <string>
#include "parser.h"
#include "staticSemantics.h"
using namespace std;

#include "scanner.h" // void testScanner(istream& input);

int main(int argc, char* argv[]) {
        if(argc == 1) { //stdin
            Node* root = parser(cin);
            staticSemantics(root);
        }

        else if (argc == 2) { // ./P3 (filename)
            string filename = string(argv[1]) + ".fs26s2"; // ./P3 (filename)
            ifstream file(filename);

            if(!file.is_open()) {
                cout << "ERROR in P3: File cannot be opened." << endl;
                return 1;
            }

            Node* root = parser(file);
            staticSemantics(root);

            file.close();
        }

        else {
            cout << "ERROR in P3: Invalid number of arguments." << endl;
            return 1;
        }

        return 0;
}
