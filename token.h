#ifndef TOKEN_H
#define TOKEN_H

#include <string>
using namespace std;

enum class TokenType {
    IdentifierTk,
    NumberTk,
    KeywordTk,

    PlusTk,
    MinusTk,
    MultiplyTk,
    ModuloTk,
    PowerTk, 

    EqualTk,

    ColonTk,

    SemicolonTk,
    DotTk,

    LeftParenTk,
    RightParenTk,
    LeftBraceTk,
    RightBraceTk,
    LeftBracketTk,
    RightBracketTk,

    DoubleEqualTk,     // ==
    DNETk, //!=
    EOFtk
};

struct Token {
    TokenType type;
    string instance;
    int lineNumber;
};

#endif