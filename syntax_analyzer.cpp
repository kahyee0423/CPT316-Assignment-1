#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cctype>
#include "lexical_analyzer.cpp"
using namespace std;

class TokenStream {
    vector<Token> tokens; //using tokens from lexical analyzer
    size_t index = 0;
public:
    TokenStream(const vector<Token> &toks) : tokens(toks) {}

    // return the current token
    Token current() {
        if(index < tokens.size()) return tokens[index];
        return {INVALID, "", (int)(tokens.empty() ? 0 : tokens.back().position + (int)tokens.back().value.size())};
    }

    // move to the next token
    void advance() { if(index < tokens.size()) index++; }

    // check if at the end of token list
    bool atEnd() { return index >= tokens.size(); }
};

// AST Node
struct ASTNode {
    string type;
    string value;
    vector<ASTNode*> children;
    ASTNode(string t, string v="") : type(t), value(v) {}
};

//Parses tokens
class Parser {
    TokenStream &ts;
    vector<string> errors;
public:
    Parser(TokenStream &stream) : ts(stream) {}

    // <stmt> → ID = <expr> ;
    // Parses a complete statement: identifier, assignment, expression, and semicolon
    ASTNode* parse_stmt() {
        ASTNode* node = new ASTNode("stmt");

        if(ts.current().type != ID){
            reportError("SyntaxError at position " + to_string(ts.current().position) + ": expected identifier");
            return node;
        }
        node->children.push_back(new ASTNode("ID", ts.current().value));
        ts.advance();

        if(ts.current().type != ASSIGN){
            reportError("SyntaxError at position " + to_string(ts.current().position) + ": expected '=' after identifier");
        }else{
            node->children.push_back(new ASTNode("ASSIGN", ts.current().value));
            ts.advance();
        }

        node->children.push_back(parse_expr());

        if(ts.current().type != SEMI) {
            if(ts.atEnd())
                reportError("SyntaxError at end of input: missing ';'");
        }else{
            node->children.push_back(new ASTNode("SEMI", ts.current().value));
            ts.advance();
        }

        // Unexpected token after ;
        if(!ts.atEnd())
            reportError("SyntaxError at position " + to_string(ts.current().position) + ": unexpected token '" + ts.current().value + "'");

        return node;
    }

    // Parses an expression: a term optionally followed by '+' or '-' and another term
    ASTNode* parse_expr() {
        ASTNode* node = new ASTNode("expr");
        node->children.push_back(parse_term());

        while(ts.current().type == OP && (ts.current().value=="+" || ts.current().value=="-")) {
            node->children.push_back(new ASTNode("OP", ts.current().value));
            ts.advance();
            node->children.push_back(parse_term());
        }
        return node;
    }

    // Parses a term: a factor optionally followed by '*' or '/' and another factor
    ASTNode* parse_term() {
        ASTNode* node = new ASTNode("term");
        node->children.push_back(parse_factor());

        while(ts.current().type == OP && (ts.current().value=="*" || ts.current().value=="/")) {
            node->children.push_back(new ASTNode("OP", ts.current().value));
            ts.advance();
            node->children.push_back(parse_factor());
        }

        return node;
    }

    // <expr> inside parentheses
    // same as <expr> but used after '('
    ASTNode* parse_expr_in_paren() {
        ASTNode* node = new ASTNode("expr");
        node->children.push_back(parse_term_in_paren());

        while(ts.current().type == OP && (ts.current().value == "+" || ts.current().value == "-")) {
            node->children.push_back(new ASTNode("OP", ts.current().value));
            ts.advance();
            node->children.push_back(parse_term_in_paren());
        }

        return node;
    }

    // <term> inside parentheses
    ASTNode* parse_term_in_paren() {
        ASTNode* node = new ASTNode("term");
        node->children.push_back(parse_factor());

        // stop if next operator is * or /
        if(ts.current().type == OP && (ts.current().value == "*" || ts.current().value == "/")) {
            return node; 
        }

        while(ts.current().type == OP && (ts.current().value == "*" || ts.current().value == "/")) {
            node->children.push_back(new ASTNode("OP", ts.current().value));
            ts.advance();
            node->children.push_back(parse_factor());
        }

        return node;
    }

    // <factor> → INT | ID | '(' <expr> ')'
    // Parses a single factor: integer, identifier, or parenthesized expression.
    ASTNode* parse_factor() {
        ASTNode* node = new ASTNode("factor");
        Token tok = ts.current();

        if(tok.type == INT || tok.type == ID) {
            node->children.push_back(new ASTNode(tok.type==INT?"INT":"ID", tok.value));
            ts.advance();
        } else if(tok.type == LPAREN) {
            node->children.push_back(new ASTNode("LPAREN", tok.value));
            ts.advance();

            node->children.push_back(parse_expr_in_paren());

            Token next = ts.current();
            if(next.type != RPAREN) {
                string msg;
                if(next.type == OP && (next.value=="*" || next.value=="/")) {
                    msg = "expected ')' before '" + next.value + "'";
                } else {
                    msg = "expected ')'";
                }
                reportError("SyntaxError at position " + to_string(next.position) + ": " + msg);
            }else{
            node->children.push_back(new ASTNode("RPAREN", next.value));
            ts.advance();
            }
        } else {
            reportError("SyntaxError at position " + to_string(tok.position) + ": unexpected token '" + tok.value + "'");
        }

        return node;
    }

    // record errors
    void reportError(const string &msg) {
        errors.push_back(msg);
    }

    const vector<string>& getErrors() const { return errors; }
};

//Print syntax tree in tree format
void printTree(ASTNode* node, ostream &out, string prefix = "", bool isLast = true, bool isRoot = true) {
    if (isRoot) {

        out << (node->value.empty() ? node->type : node->value) << "\n";
    } else {
        out << prefix;
        out << (isLast ? "└── " : "├── ");
        out << (node->value.empty() ? node->type : node->value) << "\n";

        prefix += (isLast ? "    " : "│   ");
    }

    for (size_t i = 0; i < node->children.size(); ++i) {
        printTree(node->children[i], out, prefix, i == node->children.size() - 1, false);
    }
}

int main() {
    cout << "Enter a statement (e.g., x = (3 + 5) * 2;):\n";
    string line;
    getline(cin, line);

        vector<string> errors;
        vector<Token> tokens = tokenize(line, errors);
        TokenStream ts(tokens);
        Parser parser(ts);
        ASTNode* root = parser.parse_stmt();

    // Print all syntax errors (if any)
    const auto& errs = parser.getErrors();
    if (errs.empty()) {
        // Write tree to file
        ofstream file("syntax_tree.xml");
        if(!file.is_open()) {
            cerr << "Failed to open file for writing.\n";
            return 1;
        }
        file << "Syntax Tree:\n\n";
        printTree(root, file);
        file.close();
        cout << "\nSyntax tree successfully generated and saved in 'syntax_tree.xml'.\n";
    } else {
        cout << "\nSyntax error(s):\n";
        for (const auto &e : errs) cout << e << "\n";
    }

    return 0;
}
