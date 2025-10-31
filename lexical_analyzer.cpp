/*#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cctype>
#include <iomanip>*/
#include "lexical_analyzer.h"

using namespace std;

//enum TokenType { ID, INT, OP, ASSIGN, LPAREN, RPAREN, SEMI, INVALID }; // define enum

/*struct Token { // define struct for Token
    TokenType type;
    string value;
    int position; 
};*/

// Convert TokenType to readable string
string tokenTypeToString(TokenType t) {
    switch (t) {
        case ID: 
            return "ID";
        case INT: 
            return "INT";
        case OP: 
            return "OP";
        case ASSIGN: 
            return "ASSIGN";
        case LPAREN: 
            return "LPAREN";
        case RPAREN: 
            return "RPAREN";
        case SEMI: 
            return "SEMI";
        case INVALID: 
            return "INVALID";
        default: 
            return "UNKNOWN";
    }
}

// Lexical analysis: convert input string into tokens
vector<Token> tokenize(const string &input, vector<string> &errors) {
    vector<Token> tokens;
    int n = (int)input.size();
    int pos = 0;

    while (pos < n) {
        char c = input[pos];

        // Skip whitespace (spaces, tabs)
        if (isspace(static_cast<unsigned char>(c))) {
            pos++;
            continue;
        }

        // Parse full integer (one or more digits)
        if (isdigit(static_cast<unsigned char>(c))) {
            int start = pos;
            string num;
            while (pos < n && isdigit(static_cast<unsigned char>(input[pos]))) {
                num.push_back(input[pos]);
                pos++;
            }
            tokens.push_back({INT, num, start});
            continue; // already advanced pos
        }

        // Accept only single lowercase letter as ID for alphabet
        // If a longer identifier (like 'ab' or uppercase 'A'), treat whole contiguous alpha/digit seq as INVALID
        if (isalpha(static_cast<unsigned char>(c))) {
            int start = pos;
            string seq;
            while (pos < n && (isalnum(static_cast<unsigned char>(input[pos])) || input[pos] == '_')) {
                seq.push_back(input[pos]);
                pos++;
            }
            // valid only if exactly 1 char and lowercase a-z
            if (seq.size() == 1 && islower(static_cast<unsigned char>(seq[0]))) {
                string v(1, seq[0]);
                tokens.push_back({ID, v, start});
            } else {
                // invalid identifier (either multi-char or contains uppercase/underscore)
                tokens.push_back({INVALID, seq, start});
                errors.push_back("LexicalError at position " + to_string(start) + ": invalid identifier '" + seq + "'");
            }
            continue;
        }

        // Single-character tokens and operators
        int start = pos;
        switch (c) {
            case '+': case '-': case '*': case '/':
                tokens.push_back({OP, string(1, c), start});
                pos++;
                break;
            case '=':
                tokens.push_back({ASSIGN, string(1, c), start});
                pos++;
                break;
            case '(':
                tokens.push_back({LPAREN, string(1, c), start});
                pos++;
                break;
            case ')':
                tokens.push_back({RPAREN, string(1, c), start});
                pos++;
                break;
            case ';':
                tokens.push_back({SEMI, string(1, c), start});
                pos++;
                break;
            default:
                // any other single character is invalid
                tokens.push_back({INVALID, string(1, c), start});
                errors.push_back("LexicalError at position " + to_string(start) + ": invalid character '" + string(1, c) + "'");
                pos++;
                break;
        }
    }

    return tokens;
}

// print token stream in the required readable format
void printTokenStream(const vector<Token> &tokens) {
    cout << "\nToken Stream:\n";
    for (const auto &t : tokens) {
        cout << "[" << tokenTypeToString(t.type) << ": " << t.value << "] \n";
    }
    cout << "\n";
}

// print token counts total + per-type
void printCounts(const vector<Token> &tokens) {
    map<TokenType, int> counts;
    for (const auto &t : tokens) counts[t.type]++;

    int total = 0;
    for (const auto &p : counts) total += p.second;

    cout << "\nToken Counts:\n";
    cout << "Total tokens: " << total << "\n";
    cout << "Identifiers: " << counts[ID] << "\n";
    cout << "Integers:    " << counts[INT] << "\n";
    cout << "Operators:   " << counts[OP] << "\n";
    cout << "Assignment:  " << counts[ASSIGN] << "\n";
    cout << "Parentheses: " << (counts[LPAREN] + counts[RPAREN]) << " (LPAREN: " << counts[LPAREN] << ", RPAREN: " << counts[RPAREN] << ")\n";
    cout << "Semicolon:   " << counts[SEMI] << "\n";
    cout << "Invalid:     " << counts[INVALID] << "\n";
}

// print invalid tokens with positions (explicit)
void printInvalids(const vector<Token> &tokens, const vector<string> &errors) {
    cout << "\nInvalid Tokens / Lexical Errors:\n";
    if (errors.empty()) {
        cout << "None\n";
        return;
    }
    for (const string &e : errors) {
        cout << e << "\n";
    }

    // Also list invalid token entries from tokens (optional detail)
    cout << "\n(Invalid token details)\n";
    for (const auto &t : tokens) {
        if (t.type == INVALID) {
            cout << "  token '" << t.value << "' at position " << t.position << "\n";
        }
    }
}

/*int main() {
    cout << "COMPY Lexical Analyzer\n\nEnter one expression statement\n";
    cout << "(Example: x = (3 + 5) * 2; )\n\n";

    string input;
    cout << "Input: ";
    getline(cin, input); // get input from user

    cout << "Processing your input...\n";

    vector<string> errors;
    vector<Token> tokens = tokenize(input, errors);

    printTokenStream(tokens);
    printCounts(tokens);
    printInvalids(tokens, errors);

    cout << "\nSummary: \n";
    if (!errors.empty()) { // print a short summary to indicate the program status
        cout << "Detected " << errors.size() << " lexical error(s). Parsing should not proceed until these are fixed.\n";
    } else {
        cout << "No lexical errors detected. Ready for parsing.\n";
    }

    return 0;
}*/