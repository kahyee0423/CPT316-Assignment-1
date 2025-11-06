#include <iostream>
#include <fstream>
#include "lexical_analyzer.h"
#include "syntax_analyzer.h"

using namespace std;

int main() {
    cout << "COMPY Compiler\n";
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
            cout << "\nParsing successful! Generating syntax tree...\n";

            cout << "\nSyntax Tree:\n\n";
            printTree(root, cout);

            ofstream dotFile("syntax_tree.dot");
            if (!dotFile.is_open()) {
                cerr << "Failed to open file for writing.\n";
                return 1;
            }

            dotFile << "digraph SyntaxTree {\n";
            dotFile << "  node [shape=ellipse, style=filled, fillcolor=lightyellow, fontname=\"Arial\"];\n";
            dotFile << "  edge [color=gray50];\n";
            int id = 0;
            generateGraphviz(root, dotFile, id);
            dotFile << "}\n";
            dotFile.close();
            system("dot -Tpng syntax_tree.dot -o syntax_tree.png");


            cout << "Syntax tree saved to 'syntax_tree.png'.\n";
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
