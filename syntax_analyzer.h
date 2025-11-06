#ifndef SYNTAX_ANALYZER_H
#define SYNTAX_ANALYZER_H

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include "lexical_analyzer.h"

using namespace std;

struct ASTNode {
    string type;
    string value;
    vector<ASTNode*> children;
    ASTNode(string t, string v="");
};

class TokenStream {
    vector<Token> tokens;
    size_t index = 0;
public:
    TokenStream(const vector<Token> &toks);
    Token current();
    void advance();
    bool atEnd();
};

class Parser {
    TokenStream &ts;
    vector <string> errors;

    // helper for recording errors
        void reportError(const string &msg);

public:
    Parser(TokenStream &stream);
    ASTNode* parse_stmt();
    ASTNode* parse_expr();
    ASTNode* parse_term();
    ASTNode* parse_expr_in_paren();
    ASTNode* parse_term_in_paren();
    ASTNode* parse_factor();

    const vector<string>& getErrors() const { return errors; }
};

void printTree(ASTNode* node, ostream &out, string prefix = "", bool isLast = true, bool isRoot = true);

void generateGraphviz(ASTNode* node, ofstream &out, int &id, int parentId = -1);

#endif
