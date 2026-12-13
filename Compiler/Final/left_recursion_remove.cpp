// LAB 7(a): Removing left recursion (direct and indirect)
//
// Input: one production per line, symbols separated by spaces, '#' = epsilon.
// End with END (or EOF).
//   E -> E + T | T
//   T -> T * F | F
//   F -> ( E ) | id
//   END
//
// Rule:  A -> A a1 | ... | A am | b1 | ... | bn
//   becomes  A  -> b1 A' | ... | bn A'
//            A' -> a1 A' | ... | am A' | #
#include <bits/stdc++.h>
using namespace std;

typedef vector<string> Alt;
const string EPS = "#";
map<string, vector<Alt>> G;
vector<string> order;

void readGrammar() {
    string line;
    while (getline(cin, line)) {
        if (line == "END") break;
        stringstream ss(line);
        string lhs, arrow, sym;
        if (!(ss >> lhs >> arrow)) continue;
        if (!G.count(lhs)) order.push_back(lhs);
        Alt alt;
        while (ss >> sym) {
            if (sym == "|") { G[lhs].push_back(alt); alt.clear(); }
            else alt.push_back(sym);
        }
        G[lhs].push_back(alt);
    }
}

void printGrammar(const vector<string>& nts) {
    for (const string& A : nts) {
        cout << "  " << A << " ->";
        for (size_t i = 0; i < G[A].size(); i++) {
            if (i) cout << " |";
            for (const string& s : G[A][i]) cout << " " << s;
        }
        cout << "\n";
    }
}

// Remove direct left recursion of A; returns the new non-terminal (or "")
string removeDirect(const string& A) {
    vector<Alt> alpha, beta;
    for (Alt& alt : G[A]) {
        if (!alt.empty() && alt[0] == A) alpha.push_back(Alt(alt.begin() + 1, alt.end()));
        else beta.push_back(alt);
    }
    if (alpha.empty()) return "";

    string B = A + "'";
    while (G.count(B)) B += "'";

    G[A].clear();
    for (Alt b : beta) {
        if (b.size() == 1 && b[0] == EPS) b.clear();
        b.push_back(B);
        G[A].push_back(b);
    }
    for (Alt a : alpha) {
        a.push_back(B);
        G[B].push_back(a);
    }
    G[B].push_back({EPS});
    return B;
}

int main() {
    cout << "Enter productions (END to finish):\n";
    readGrammar();
    if (order.empty()) { cout << "No grammar given.\n"; return 0; }

    cout << "\nGiven grammar:\n";
    printGrammar(order);

    vector<string> result;
    for (size_t i = 0; i < order.size(); i++) {
        const string& Ai = order[i];
        // Substitute Aj (j < i) when Ai -> Aj gamma  (removes indirect recursion)
        for (size_t j = 0; j < i; j++) {
            const string& Aj = order[j];
            vector<Alt> updated;
            for (Alt& alt : G[Ai]) {
                if (!alt.empty() && alt[0] == Aj) {
                    for (const Alt& d : G[Aj]) {
                        Alt n;
                        for (const string& s : d) if (s != EPS) n.push_back(s);
                        n.insert(n.end(), alt.begin() + 1, alt.end());
                        if (n.empty()) n.push_back(EPS);
                        updated.push_back(n);
                    }
                } else updated.push_back(alt);
            }
            G[Ai] = updated;
        }
        result.push_back(Ai);
        string B = removeDirect(Ai);
        if (!B.empty()) result.push_back(B);
    }

    cout << "\nGrammar without left recursion:\n";
    printGrammar(result);
}
