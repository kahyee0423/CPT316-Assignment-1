#include <iostream>
#include <fstream>
#include "lexical_analyzer.h"
#include "syntax_analyzer.h"

using namespace std;

int main() {
    cout << "COMPY Compiler Frontend\n";
    cout << "Enter an expression statement (e.g., x = (3 + 5) * 2;):\n> ";

    string input;
    getline(cin, input);

    // === Lexical Analysis ===
    cout << "\n=== Lexical Analysis ===";
    vector<string> errors;
    vector<Token> tokens = tokenize(input, errors);

    printTokenStream(tokens);
    printCounts(tokens);
    printInvalids(tokens, errors);

    if (!errors.empty()) {
        cout << "\nLexical errors detected. Fix them before parsing.\n";
        return 1;
    }

    // === Syntax Analysis ===
    cout << "\n=== Syntax Analysis ===";
    try {
        TokenStream ts(tokens);
        Parser parser(ts);
        ASTNode* root = parser.parse_stmt();

        // 🔹 NEW BLOCK: check for syntax errors collected by parser
        const auto& errs = parser.getErrors();
        if (errs.empty()) {
            cout << "\n✅ Parsing successful! Generating syntax tree...\n";

            ofstream file("syntax_tree.xml");
            if (!file.is_open()) {
                cerr << "Failed to open file for writing.\n";
                return 1;
            }

            file << "Syntax Tree:\n\n";
            printTree(root, file);
            file.close();
            cout << "\nSyntax Tree:\n\n";
            printTree(root, cout);


            cout << "Syntax tree saved to 'syntax_tree.xml'.\n";
        } else {
            cout << "\nSyntax error(s):\n";
            for (const auto &e : errs)
                cout << e << "\n";
        }

    } catch (exception &e) {
        cerr << e.what() << endl;
    }

    return 0;
}
