// Lab 1 - Activities 4 & 5: logical equivalences and proposition classification
// Build: g++ -std=c++17 -Wall -Wextra lab1-3.cpp -o lab1-3
#include <iostream>
#include <iomanip>
#include <functional>
#include <array>
#include <string>
#include <vector>
using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }
bool iff(bool p, bool q) { return p == q; }

// A law compares two Boolean expressions over 1, 2, or 3 variables.
struct Law {
    string name;
    int vars;
    function<bool(bool, bool, bool)> lhs;
    function<bool(bool, bool, bool)> rhs;
};

bool checkLaw(const Law& law) {
    cout << "\n" << law.name << '\n';
    cout << setw(3) << "p";
    if (law.vars >= 2) cout << setw(3) << "q";
    if (law.vars >= 3) cout << setw(3) << "r";
    cout << setw(7) << "LHS" << setw(7) << "RHS" << setw(7) << "Equal" << '\n';

    bool allEqual = true;
    // Iterate masks high to low so the rows are ordered T-first.
    for (int mask = (1 << law.vars) - 1; mask >= 0; --mask) {
        array<bool, 3> v{};
        for (int i = 0; i < law.vars; ++i)
            v[i] = (mask >> (law.vars - 1 - i)) & 1;

        bool a = law.lhs(v[0], v[1], v[2]);
        bool b = law.rhs(v[0], v[1], v[2]);
        bool equal = (a == b);
        allEqual = allEqual && equal;

        cout << setw(3) << tf(v[0]);
        if (law.vars >= 2) cout << setw(3) << tf(v[1]);
        if (law.vars >= 3) cout << setw(3) << tf(v[2]);
        cout << setw(7) << tf(a) << setw(7) << tf(b)
             << setw(7) << (equal ? "yes" : "NO") << '\n';
    }

    cout << "  => " << (allEqual ? "equivalent" : "NOT equivalent") << '\n';
    return allEqual;
}

enum class Kind { Tautology, Contradiction, Contingency };

const char* kindName(Kind k) {
    switch (k) {
        case Kind::Tautology:     return "tautology";
        case Kind::Contradiction: return "contradiction";
        case Kind::Contingency:   return "contingency";
    }
    return "unknown";
}

Kind classify(const function<bool(bool, bool)>& f, int vars) {
    bool anyTrue = false, anyFalse = false;
    for (int mask = (1 << vars) - 1; mask >= 0; --mask) {
        bool p = vars >= 1 ? (mask >> (vars - 1)) & 1 : false;
        bool q = vars >= 2 ? (mask & 1) : false;
        bool v = f(p, q);
        anyTrue = anyTrue || v;
        anyFalse = anyFalse || !v;
    }
    if (!anyFalse) return Kind::Tautology;
    if (!anyTrue) return Kind::Contradiction;
    return Kind::Contingency;
}

void classifyDemo(const string& name, int vars,
                  const function<bool(bool, bool)>& f) {
    cout << "\n" << name << '\n';
    cout << setw(3) << "p";
    if (vars >= 2) cout << setw(3) << "q";
    cout << setw(7) << "value" << '\n';

    for (int mask = (1 << vars) - 1; mask >= 0; --mask) {
        bool p = vars >= 1 ? (mask >> (vars - 1)) & 1 : false;
        bool q = vars >= 2 ? (mask & 1) : false;
        cout << setw(3) << tf(p);
        if (vars >= 2) cout << setw(3) << tf(q);
        cout << setw(7) << tf(f(p, q)) << '\n';
    }
    cout << "  => " << kindName(classify(f, vars)) << '\n';
}

int main() {
    cout << "Activity 4 - Logical equivalences\n";

    const vector<Law> laws = {
        {"Identity: p AND T == p", 1,
         [](bool p, bool, bool) { return p && true; },
         [](bool p, bool, bool) { return p; }},
        {"Identity: p OR F == p", 1,
         [](bool p, bool, bool) { return p || false; },
         [](bool p, bool, bool) { return p; }},
        {"Domination: p OR T == T", 1,
         [](bool p, bool, bool) { return p || true; },
         [](bool, bool, bool) { return true; }},
        {"Domination: p AND F == F", 1,
         [](bool p, bool, bool) { return p && false; },
         [](bool, bool, bool) { return false; }},
        {"Idempotent: p AND p == p", 1,
         [](bool p, bool, bool) { return p && p; },
         [](bool p, bool, bool) { return p; }},
        {"Idempotent: p OR p == p", 1,
         [](bool p, bool, bool) { return p || p; },
         [](bool p, bool, bool) { return p; }},
        {"Double negation: NOT NOT p == p", 1,
         [](bool p, bool, bool) { return !!p; },
         [](bool p, bool, bool) { return p; }},
        {"Commutative: p AND q == q AND p", 2,
         [](bool p, bool q, bool) { return p && q; },
         [](bool p, bool q, bool) { return q && p; }},
        {"Commutative: p OR q == q OR p", 2,
         [](bool p, bool q, bool) { return p || q; },
         [](bool p, bool q, bool) { return q || p; }},
        {"Associative: (p AND q) AND r == p AND (q AND r)", 3,
         [](bool p, bool q, bool r) { return (p && q) && r; },
         [](bool p, bool q, bool r) { return p && (q && r); }},
        {"Associative: (p OR q) OR r == p OR (q OR r)", 3,
         [](bool p, bool q, bool r) { return (p || q) || r; },
         [](bool p, bool q, bool r) { return p || (q || r); }},
        {"Distributive: p AND (q OR r) == (p AND q) OR (p AND r)", 3,
         [](bool p, bool q, bool r) { return p && (q || r); },
         [](bool p, bool q, bool r) { return (p && q) || (p && r); }},
        {"Distributive: p OR (q AND r) == (p OR q) AND (p OR r)", 3,
         [](bool p, bool q, bool r) { return p || (q && r); },
         [](bool p, bool q, bool r) { return (p || q) && (p || r); }},
        {"De Morgan: NOT (p AND q) == (NOT p) OR (NOT q)", 2,
         [](bool p, bool q, bool) { return !(p && q); },
         [](bool p, bool q, bool) { return !p || !q; }},
        {"De Morgan: NOT (p OR q) == (NOT p) AND (NOT q)", 2,
         [](bool p, bool q, bool) { return !(p || q); },
         [](bool p, bool q, bool) { return !p && !q; }},
        {"Absorption: p OR (p AND q) == p", 2,
         [](bool p, bool q, bool) { return p || (p && q); },
         [](bool p, bool, bool) { return p; }},
        {"Absorption: p AND (p OR q) == p", 2,
         [](bool p, bool q, bool) { return p && (p || q); },
         [](bool p, bool, bool) { return p; }},
        {"Negation: p OR (NOT p) == T", 1,
         [](bool p, bool, bool) { return p || !p; },
         [](bool, bool, bool) { return true; }},
        {"Negation: p AND (NOT p) == F", 1,
         [](bool p, bool, bool) { return p && !p; },
         [](bool, bool, bool) { return false; }},
        {"Implication: p -> q == (NOT p) OR q", 2,
         [](bool p, bool q, bool) { return implies(p, q); },
         [](bool p, bool q, bool) { return !p || q; }},
        {"Negated implication: NOT (p -> q) == p AND (NOT q)", 2,
         [](bool p, bool q, bool) { return !implies(p, q); },
         [](bool p, bool q, bool) { return p && !q; }},
        {"Contraposition: p -> q == (NOT q) -> (NOT p)", 2,
         [](bool p, bool q, bool) { return implies(p, q); },
         [](bool p, bool q, bool) { return implies(!q, !p); }},
        {"Biconditional: p <-> q == (p -> q) AND (q -> p)", 2,
         [](bool p, bool q, bool) { return iff(p, q); },
         [](bool p, bool q, bool) { return implies(p, q) && implies(q, p); }},
        {"Biconditional: p <-> q == (p AND q) OR ((NOT p) AND (NOT q))", 2,
         [](bool p, bool q, bool) { return iff(p, q); },
         [](bool p, bool q, bool) { return (p && q) || (!p && !q); }},
        {"XOR: p XOR q == (p OR q) AND NOT (p AND q)", 2,
         [](bool p, bool q, bool) { return p != q; },
         [](bool p, bool q, bool) { return (p || q) && !(p && q); }},
        {"XOR: p XOR q == NOT (p <-> q)", 2,
         [](bool p, bool q, bool) { return p != q; },
         [](bool p, bool q, bool) { return !iff(p, q); }},
    };

    bool allLaws = true;
    for (const Law& law : laws)
        allLaws = checkLaw(law) && allLaws;

    cout << "\nAll equivalences verified: " << boolalpha << allLaws << '\n';

    cout << "\nActivity 5 - Classification\n";
    classifyDemo("p OR NOT p", 1, [](bool p, bool) { return p || !p; });
    classifyDemo("p AND NOT p", 1, [](bool p, bool) { return p && !p; });
    classifyDemo("p AND q", 2, [](bool p, bool q) { return p && q; });

    return 0;
}
