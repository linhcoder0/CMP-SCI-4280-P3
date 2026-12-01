#include <iostream>
#include <cstdlib>
#include "parser.h"
#include "scanner.h"
#include "token.h"

using namespace std;

Token tk;

istream* inputStream;

Node* parser(istream& input) {
    inputStream = &input;
    tk = scanner(*inputStream); //get first tk

    Node* root = program(); // build parse tree starting with program()

    //check for extra tk
    if (tk.type != TokenType::EOFtk) {
        cerr << "PARSER ERROR: Unexpected token '" << tk.instance << "' on line " << tk.lineNumber << endl;
        exit(1);
    }

    return root;
}

void testTree(Node* node, int depth) {
    if (node == nullptr) {
        return; //if node empty, stop
    }

    // indent according to the node's depth
    for (int i = 0; i < depth; i++) {
        cout << "  ";
    }

    cout << node->label; //print node label

    if (!node->value.empty()) {
        cout << ": " << node->value; //prints stored values
    }

    cout << endl;

    // print each child recursively
    for (int i = 0; i < node->children.size(); i++) {
        testTree(node->children[i], depth + 1);
    }

    return;
}



void match(TokenType expected, string instance = "") {//check if current tk matches what parser expects
    //check if token type is wrong or instance doesn't match
    if (tk.type != expected || (!instance.empty() && tk.instance != instance)) {
        if (tk.type == TokenType::EOFtk) {
            cerr << "PARSER ERROR: Unexpected token 'EOF' on line " << tk.lineNumber << endl;
        }
        else {
            cerr << "PARSER ERROR: Unexpected token '" << tk.instance << "' on line " << tk.lineNumber << endl;
        }        
        exit(1);
    }

    tk = scanner(*inputStream); //if tk matches, get next tk from scanner
}
// <program>  ->     <vars> <block> 
// <vars>         ->     empty | identifier % integer <vars>
// <block>       ->     go <vars> <stats> og
// <stats>        ->     <stat> | <stat> ;  <stats> 
// <stat>          ->     <in>   | <out>   | <block> | <cond>  | <iter>  | <assign>
// <in>             ->     in identifier 
// <out>           ->     out <exp> 
// <cond>        ->     if ( <exp> <rel> <exp>) <stat> fi
// <iter>           ->     loop <stat> ( <exp> <rel> <exp> ) pool
// <assign>      ->     var identifier = <exp>
// <rel>            ->      .le | .lt | .ge | .gt | == | !=                              
// <exp>          ->      <M> * <exp> | <M> 
// <M>             ->      <N> + <M> | <N> - <M> | <N>      
// <N>             ->      - <N> |  <R>
// <R>              ->      ( <exp> )  | identifier | integer   

//For each <nonterminal>, use a void function named after the <nonterminal>  

Node* program() { // <program> -> <vars> <block>
    Node* node = new Node{"program", "", {}}; // create root node

    node->children.push_back(vars()); //call vars, then attach its subtree
    node->children.push_back(block()); //call block, then attach its subtree
    return node;
}

Node* vars() { // <vars>         ->     empty | identifier % integer <vars>
    Node* node = new Node{"vars", "", {}}; // create vars node

    if (tk.type == TokenType::IdentifierTk) {
        node->value = tk.instance; //save identifier
        match(TokenType::IdentifierTk); //make sure it is an identifier

        node->value += " " + tk.instance; //save %
        match(TokenType::ModuloTk);

        node->value += " " + tk.instance; //save integer
        match(TokenType::NumberTk);

        node->children.push_back(vars()); //check for more variables w/ recursion
    }

    return node; // return vars subtree
    }

Node* block() { // <block> -> go <vars> <stats> og
    Node* node = new Node{"block", "", {}}; // create block node

    match(TokenType::KeywordTk, "go"); 

    node->children.push_back(vars()); //call vars, then attach its subtree

    node->children.push_back(stats()); //call stats, then attach its subtree

    match(TokenType::KeywordTk, "og");

    return node; //return block node
}

Node* stats() { // <stats> -> <stat> | <stat> ; <stats>
    Node* node = new Node{"stats", "", {}}; // create stats node

    node->children.push_back(stat()); //call stat, then attach its subtree

    if (tk.type == TokenType::SemicolonTk) {
        node->value = tk.instance; //save ;
        match(TokenType::SemicolonTk);

        node->children.push_back(stats()); // attach recursive stats subtree
    }

    return node;
}

Node* stat() {// <stat>          ->     <in>   | <out>   | <block> | <cond>  | <iter>  | <assign>
    Node* node = new Node{"stat", "", {}}; // create stat node

    if (tk.type == TokenType::KeywordTk && tk.instance == "in") {
            node->children.push_back(in());
        }
        else if (tk.type == TokenType::KeywordTk && tk.instance == "out") {
            node->children.push_back(out());
        }
        else if (tk.type == TokenType::KeywordTk && tk.instance == "go") {
            node->children.push_back(block());
        }
        else if (tk.type == TokenType::KeywordTk && tk.instance == "if") {
            node->children.push_back(cond());
        }
        else if (tk.type == TokenType::KeywordTk && tk.instance == "loop") {
            node->children.push_back(iter());
        }
        else if (tk.type == TokenType::KeywordTk && tk.instance == "var") {
            node->children.push_back(assign());
        }
        else {
            if (tk.type == TokenType::EOFtk) {
                cerr << "PARSER ERROR: Unexpected token 'EOF' on line " << tk.lineNumber << endl;
            }
            else {
                cerr << "PARSER ERROR: Unexpected token '" << tk.instance << "' on line " << tk.lineNumber << endl;
            }        
            exit(1);
        }
        return node;
}

Node* in() { // <in> -> in identifier
    Node* node = new Node{"in", "", {}}; //create in node

    match(TokenType::KeywordTk, "in");

    node->value = tk.instance;
    match(TokenType::IdentifierTk);

    return node;
}

Node* out() { // <out> -> out <exp>
    Node* node = new Node{"out", "", {}}; // create out node

    match(TokenType::KeywordTk, "out");

    node->children.push_back(exp());

    return node;
}

Node* cond() { // <cond> -> if ( <exp> <rel> <exp> ) <stat> fi
    Node* node = new Node{"cond", "", {}}; // create cond node


    match(TokenType::KeywordTk, "if");

    node->value = tk.instance;
    match(TokenType::LeftParenTk);

    node->children.push_back(exp());
    node->children.push_back(rel());
    node->children.push_back(exp());

    node->value += " " + tk.instance;
    match(TokenType::RightParenTk);

    node->children.push_back(stat());

    match(TokenType::KeywordTk, "fi");

    return node;
}

Node* iter() { // <iter> -> loop <stat> ( <exp> <rel> <exp> ) pool
    Node* node = new Node{"iter", "", {}}; // create iter node

    match(TokenType::KeywordTk, "loop");

    node->children.push_back(stat());

    node->value = tk.instance;
    match(TokenType::LeftParenTk);

    node->children.push_back(exp());
    node->children.push_back(rel());
    node->children.push_back(exp());

    node->value += " " + tk.instance;
    match(TokenType::RightParenTk);

    match(TokenType::KeywordTk, "pool");

    return node;
}

Node* assign() { // <assign> -> var identifier = <exp>
    Node* node = new Node{"assign", "", {}}; // create assign node

    match(TokenType::KeywordTk, "var");

    node->value = tk.instance;
    match(TokenType::IdentifierTk);

    node->value += " " + tk.instance;
    match(TokenType::EqualTk);

    node->children.push_back(exp());

    return node;
}

Node* rel() { // <rel> -> .le | .lt | .ge | .gt | == | !=
    Node* node = new Node{"rel", "", {}}; // create rel node

    if (tk.type == TokenType::DotTk) {
        node->value = tk.instance;
        match(TokenType::DotTk);
    }
    else if (tk.type == TokenType::DoubleEqualTk) {
        node->value = tk.instance;
        match(TokenType::DoubleEqualTk);
    }
    else if (tk.type == TokenType::DNETk) {
        node->value = tk.instance;
        match(TokenType::DNETk);
    }
    else {
        if (tk.type == TokenType::EOFtk) {
            cerr << "PARSER ERROR: Unexpected token 'EOF' on line " << tk.lineNumber << endl;
        }
        else {
            cerr << "PARSER ERROR: Unexpected token '" << tk.instance << "' on line " << tk.lineNumber << endl;
        }        
        exit(1);
    }

    return node;
}

Node* exp() { // <exp> -> <M> * <exp> | <M>
    Node* node = new Node{"exp", "", {}}; // create exp node

    node->children.push_back(M());

    if (tk.type == TokenType::MultiplyTk) {
        node->value = tk.instance;
        match(TokenType::MultiplyTk);

        node->children.push_back(exp()); // attach recursive exp subtree
    }

    return node;
}

Node* M() { // <M> -> <N> + <M> | <N> - <M> | <N>
    Node* node = new Node{"M", "", {}}; // create M node

    node->children.push_back(N());

    if (tk.type == TokenType::PlusTk) {
        node->value = tk.instance;
        match(TokenType::PlusTk);

        node->children.push_back(M());
    }
    else if (tk.type == TokenType::MinusTk) {
        node->value = tk.instance;
        match(TokenType::MinusTk);

        node->children.push_back(M());
    }

    return node;
}

Node* N() { // <N> -> - <N> | <R>
    Node* node = new Node{"N", "", {}}; // create N node

    if (tk.type == TokenType::MinusTk) {
        node->value = tk.instance;
        match(TokenType::MinusTk);

        node->children.push_back(N());
    }
    else {
        node->children.push_back(R());    
    }

    return node;
}

Node* R() { // <R> -> ( <exp> ) | identifier | integer
    Node* node = new Node{"R", "", {}}; // create R node

    if (tk.type == TokenType::LeftParenTk) {
        node->value = tk.instance;
        match(TokenType::LeftParenTk);

        node->children.push_back(exp());

        node->value += " " + tk.instance;
        match(TokenType::RightParenTk);
    }
    else if (tk.type == TokenType::IdentifierTk) {
        node->value = tk.instance;
        match(TokenType::IdentifierTk);
    }
    else if (tk.type == TokenType::NumberTk) {
        node->value = tk.instance;
        match(TokenType::NumberTk);
    }
    else {
        if (tk.type == TokenType::EOFtk) {
            cerr << "PARSER ERROR: Unexpected token 'EOF' on line " << tk.lineNumber << endl;
        }
        else {
            cerr << "PARSER ERROR: Unexpected token '" << tk.instance << "' on line " << tk.lineNumber << endl;
        }        
        exit(1);
    }

    return node;
}