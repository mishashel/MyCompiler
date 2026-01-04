#pragma once

#include "Lekser.h"
#include "Checker.h"

using namespace std;

int main() {

    setlocale(LC_ALL, "ru");

    Lekser lexer;
    Checker checker;
    lexer.start();
    
    lexer.hash << cout;

    for (auto elem : lexer.oshibki) {
        cout << elem << "\n";
    }
    cout << "\n";

    auto root = lexer.parser.getRoot();
    if (root) {
        cout << "\nAST:\n";
        printAST(root);

       
        if (checker.check(*root))
        {
            cout << "Correct!\n";
            
            cout << checker.polskaDescrs(*(*root).children[1]);
            cout << checker.polskaOperators(*(*root).children[2]);
        }
        else
        {
            cout << "Incorrect code!\n";
        }

    }
    else {
        cout << "Parsing incomplete or failed. Errors:\n";
        for (auto& e : lexer.parser.getErrors()) 
            cout << e << "\n";
    }

    return 0;

}
