#ifndef LEXICAL_ANALYZER_H
#define LEXICAL_ANALYZER_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cctype>

using namespace std;

enum TokenType { ID, INT, OP, ASSIGN, LPAREN, RPAREN, SEMI, INVALID };

struct Token {
    TokenType type;
    string value;
    int position;
};

string tokenTypeToString(TokenType t);
vector<Token> tokenize(const string &input, vector<string> &errors);
void printTokenStream(const vector<Token> &tokens);
void printCounts(const vector<Token> &tokens);
void printInvalids(const vector<Token> &tokens, const vector<string> &errors);

#endif
