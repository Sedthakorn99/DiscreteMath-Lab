// Lab 1 - Activities 1 & 2: fundamental connectives and conditional variants
// Build: g++ -std=c++17 -Wall -Wextra lab1-1.cpp -o lab1-1
#include <iostream>
#include <initializer_list>
#include <iomanip>
using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }

int main() {
    cout << "Activity 1 - Fundamental connectives\n";
    for (const char* h : {"p", "q", "!p", "!q", "AND", "OR", "XOR",
                          "p->q", "p<->q", "NAND", "NOR"})
        cout << setw(8) << h;
    cout << '\n';

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool v : {p, q, !p, !q, p && q, p || q, p != q,
                           implies(p, q), p == q, !(p && q), !(p || q)})
                cout << setw(8) << tf(v);
            cout << '\n';
        }
    }

    cout << "\nActivity 2 - Conditional variants\n";
    cout << setw(4) << "p" << setw(4) << "q" << setw(10) << "p->q"
         << setw(18) << "converse q->p" << setw(20) << "inverse !p->!q"
         << setw(28) << "contrapositive !q->!p" << '\n';

    bool samePairs = true;
    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            bool conditional = implies(p, q);
            bool converse = implies(q, p);
            bool inverse = implies(!p, !q);
            bool contrapositive = implies(!q, !p);
            cout << setw(4) << tf(p) << setw(4) << tf(q)
                 << setw(10) << tf(conditional)
                 << setw(18) << tf(converse)
                 << setw(20) << tf(inverse)
                 << setw(28) << tf(contrapositive) << '\n';
            samePairs = samePairs && (conditional == contrapositive)
                                  && (converse == inverse);
        }
    }

    cout << "Conditional == contrapositive and converse == inverse: "
         << boolalpha << samePairs << '\n';
    cout << "A conditional is false only when p is true and q is false.\n";
    return 0;
}
