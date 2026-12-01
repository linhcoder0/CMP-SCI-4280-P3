#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include <cctype> //isdigit
#include "token.h"
#include "scanner.h"
using namespace std;


void testScanner(istream& input) {
    Token token = scanner(input);

    while (true) {
        cout << "Line #" << token.lineNumber << ": ";

        if (token.type == TokenType::IdentifierTk) {
            cout << "IdentifierTk";
        }

        if (token.type == TokenType::NumberTk) {
            cout << "NumberTk";
        }

        if (token.type == TokenType::KeywordTk) {
            cout << "KeywordTk";
        }

        if (token.type == TokenType::PlusTk) {
            cout << "PlusTk";
        }

        if (token.type == TokenType::MinusTk) {
            cout << "MinusTk";
        }

        if (token.type == TokenType::MultiplyTk) {
            cout << "MultiplyTk";
        }

        if (token.type == TokenType::ModuloTk) {
            cout << "ModuloTk";
        }

        if (token.type == TokenType::PowerTk) {
            cout << "PowerTk";
        }

        if (token.type == TokenType::EqualTk) {
            cout << "EqualTk";
        }

        if (token.type == TokenType::ColonTk) {
            cout << "ColonTk";
        }

        if (token.type == TokenType::SemicolonTk) {
            cout << "SemicolonTk";
        }

        if (token.type == TokenType::DotTk) {
            cout << "DotTk";
        }

        if (token.type == TokenType::LeftParenTk) {
            cout << "LeftParenTk";
        }

        if (token.type == TokenType::RightParenTk) {
            cout << "RightParenTk";
        }

        if (token.type == TokenType::LeftBraceTk) {
            cout << "LeftBraceTk";
        }

        if (token.type == TokenType::RightBraceTk) {
            cout << "RightBraceTk";
        }

        if (token.type == TokenType::LeftBracketTk) {
            cout << "LeftBracketTk";
        }

        if (token.type == TokenType::RightBracketTk) {
            cout << "RightBracketTk";
        }

        if (token.type == TokenType::DoubleEqualTk) {
            cout << "DoubleEqualTk";
        }

        if (token.type == TokenType::DNETk) {
            cout << "DNETk";
        }
        if (token.type == TokenType::EOFtk) {
            cout << "EOFtk" << endl;
            break;
        }

        cout << ": " << token.instance << endl;

        token = scanner(input);
    }
}

Token scanner (istream& input){
    static int lineNumber = 1;
    int a;

    while ((a = input.get()) != EOF) {
        if (isspace(a)) {
            if (a == '\n') {
                lineNumber++;
            }
            continue;
        }

        if (a == '@') {
            while ((a = input.get()) != EOF && a != '\n') {
                // Ignore comment contents
            }

            if (a == '\n') {
                lineNumber++;
            }

            continue;
        }


        if (isalnum(a)) { 

            string word;
            word += char(a);

            bool startsWithDigit = isdigit(a);
            bool hasNonDigit = !isdigit(a);

            while (isalnum(input.peek())) {
                int next = input.get();
                word += char(next);

                if (!isdigit(next)) {
                    hasNonDigit = true;
                }
            }

            if (startsWithDigit && hasNonDigit) {
                cerr << "LEXICAL ERROR: Invalid Identifier '"
                    << word << "' on line " << lineNumber << endl;
                exit(1);
            }

            if (hasNonDigit) {
                if (word == "go" ||
                    word == "og" ||
                    word == "if" ||
                    word == "fi" ||
                    word == "loop" ||
                    word == "pool" ||
                    word == "var" ||
                    word == "in" ||
                    word == "out" ||
                    word == "func" ||
                    word == "ret") {
                    return {TokenType::KeywordTk, word, lineNumber};
                }



    //             Identifiers

    // begin with the letter x
    // continue with any number digits 
    //     you may assume no identifier is longer than 8 characters (in testing, this is intended to make it easier not harder)


                if (word[0] != 'x') {
                    cerr << "LEXICAL ERROR: Invalid identifier '"
                        << word << "' on line " << lineNumber << endl;
                    exit(1);
                }

                for (size_t i = 1; i < word.size(); i++) {
                    if (!isdigit(word[i])) {
                        cerr << "LEXICAL ERROR: Invalid identifier '"
                            << word << "' on line " << lineNumber << endl;
                        exit(1);
                    }
                }

                return {TokenType::IdentifierTk, word, lineNumber};
            }

        return {TokenType::NumberTk, word, lineNumber};
        }

        if (a == '+') {
            return {TokenType::PlusTk, "+", lineNumber};
        }
        if (a == '-') {
            return {TokenType::MinusTk, "-", lineNumber};
        }
        if (a == '*') {
            return {TokenType::MultiplyTk, "*", lineNumber};
        }
        if (a == '%') {
            return {TokenType::ModuloTk, "%", lineNumber};
        }
        if (a == '^') {
            return {TokenType::PowerTk, "^", lineNumber};
        }
        if (a == '=') {
            int next = input.peek();

            if (next == '=') {
                input.get();
                return {TokenType::DoubleEqualTk, "==", lineNumber};
            }

            return {TokenType::EqualTk, "=", lineNumber};
        }
        if (a == ':') {
            return {TokenType::ColonTk, ":", lineNumber};
        }
        if (a == ';') {
            return {TokenType::SemicolonTk, ";", lineNumber};
        }
        if (a == '(') {
            return {TokenType::LeftParenTk, "(", lineNumber};
        }
        if (a == ')') {
            return {TokenType::RightParenTk, ")", lineNumber};
        }
        if (a == '{') {
            return {TokenType::LeftBraceTk, "{", lineNumber};
        }
        if (a == '}') {
            return {TokenType::RightBraceTk, "}", lineNumber};
        }
        if (a == '[') {
            return {TokenType::LeftBracketTk, "[", lineNumber};
        }
        if (a == ']') {
            return {TokenType::RightBracketTk, "]", lineNumber};
        }
        if (a == '.') {
            string op = ".";

            while (isalpha(input.peek())) {
                op += char(input.get());
            }

            if (op == ".le" ||
                op == ".lt" ||
                op == ".ge" ||
                op == ".gt") {
                return {TokenType::DotTk, op, lineNumber};
            }

            cerr << "LEXICAL ERROR: Invalid operator '"
                << op << "' on line " << lineNumber << endl;
            exit(1);
        }
        if (a == '!') {
            if (input.peek() == '=') {
                input.get();
                return {TokenType::DNETk, "!=", lineNumber};
            }

            cerr << "LEXICAL ERROR: Invalid operator '!' on line "
                << lineNumber << endl;
            exit(1);
        }
        cerr << "LEXICAL ERROR: Invalid character '"
            << char(a) << "' on line " << lineNumber << endl;

        exit(1);
    }

    return {TokenType::EOFtk, "", lineNumber};

}