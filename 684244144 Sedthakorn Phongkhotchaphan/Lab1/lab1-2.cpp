// Lab 1 - Activity 3: compound propositions over p, q, and r
// Build: g++ -std=c++17 -Wall -Wextra lab1-2.cpp -o lab1-2
#include <iostream>
#include <iomanip>
using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }

int main() {
    cout << "Activity 3 - Compound propositions\n";
    cout << setw(2) << "p" << setw(2) << "q" << setw(2) << "r" << " | "
         << setw(8) << "p AND q" << setw(8) << "NOT r"
         << setw(20) << "(p AND q) OR NOT r"
         << setw(16) << "(p AND q)->r" << '\n';

    bool anyTrueOr = false, anyFalseOr = false;
    bool anyTrueImp = false, anyFalseImp = false;

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool r : {true, false}) {
                bool andPQ = p && q;
                bool notR = !r;
                bool exprOr = andPQ || notR;
                bool exprImp = implies(andPQ, r);

                cout << setw(2) << tf(p) << setw(2) << tf(q) << setw(2) << tf(r)
                     << " | "
                     << setw(8) << tf(andPQ) << setw(8) << tf(notR)
                     << setw(20) << tf(exprOr)
                     << setw(16) << tf(exprImp) << '\n';

                anyTrueOr = anyTrueOr || exprOr;
                anyFalseOr = anyFalseOr || !exprOr;
                anyTrueImp = anyTrueImp || exprImp;
                anyFalseImp = anyFalseImp || !exprImp;
            }
        }
    }

    auto kind = [](bool anyTrue, bool anyFalse) -> const char* {
        if (!anyFalse) return "tautology";
        if (!anyTrue) return "contradiction";
        return "contingency";
    };

    cout << "(p AND q) OR NOT r is a " << kind(anyTrueOr, anyFalseOr) << '\n';
    cout << "(p AND q)->r is a " << kind(anyTrueImp, anyFalseImp) << '\n';
    return 0;
}
