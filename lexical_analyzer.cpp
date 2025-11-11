#include "lexical_analyzer.h"

using namespace std;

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

        // Skip whitespace
        if (isspace(static_cast<unsigned char>(c))) {
            pos++;
            continue;
        }

        int start = pos;

        // If digit: try to consume all consecutive digits
        if (isdigit(static_cast<unsigned char>(c))) {
            string num;
            while (pos < n) {
                char ch = input[pos];
                if (ch == '0' || ch == '1' || ch == '2' || ch == '3' || ch == '4' ||
                    ch == '5' || ch == '6' || ch == '7' || ch == '8' || ch == '9') {
                    num.push_back(ch);
                    pos++;
                } else {
                    break;
                }
            }
            // After digits, check if next char is letter or underscore, making it invalid
            if (pos < n && (isalpha(input[pos]) || input[pos] == '_')) {
                // Consume invalid trailing part
                while (pos < n && (isalnum(input[pos]) || input[pos] == '_')) {
                    num.push_back(input[pos]);
                    pos++;
                }
                tokens.push_back({INVALID, num, start});
                errors.push_back("LexicalError at position " + to_string(start) + ": invalid token '" + num + "'");
            } else {
                tokens.push_back({INT, num, start});
            }
            continue;
        }

        // If letter: consume all alphanumeric/underscore chars
        if (isalpha(static_cast<unsigned char>(c))) {
            string seq;
            while (pos < n && (isalnum(static_cast<unsigned char>(input[pos])) || input[pos] == '_')) {
                seq.push_back(input[pos]);
                pos++;
            }
            // Only valid if single lowercase letter
            if (seq.size() == 1 && 
                seq == "a" || seq == "b" || seq == "c" || seq == "d" || seq == "e" ||
                seq == "f" || seq == "g" || seq == "h" || seq == "i" || seq == "j" ||
                seq == "k" || seq == "l" || seq == "m" || seq == "n" || seq == "o" ||
                seq == "p" || seq == "q" || seq == "r" || seq == "s" || seq == "t" ||
                seq == "u" || seq == "v" || seq == "w" || seq == "x" || seq == "y" || seq == "z"){
                tokens.push_back({ID, seq, start});
            } else {
                tokens.push_back({INVALID, seq, start});
                errors.push_back("LexicalError at position " + to_string(start) + ": invalid identifier '" + seq + "'");
            }
            continue;
        }

        // Single-character tokens and operators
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

    cout << "\n(Invalid token details)\n";
    for (const auto &t : tokens) {
        if (t.type == INVALID) {
            cout << "  token '" << t.value << "' at position " << t.position << "\n";
        }
    }
}
