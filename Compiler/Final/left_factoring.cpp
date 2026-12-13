// LAB 7(b): Left factoring
//
// Input: one production per line, symbols separated by spaces, '#' = epsilon.
// End with END (or EOF).
//   S -> i E t S | i E t S e S | a
//   E -> b
//   END
//
// Rule:  A -> a b1 | a b2 | ... | g
//   becomes  A  -> a A' | g
//            A' -> b1 | b2 | ...      (an empty bi becomes #)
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

void printGrammar() {
    for (const string& A : order) {
        cout << "  " << A << " ->";
        for (size_t i = 0; i < G[A].size(); i++) {
            if (i) cout << " |";
            for (const string& s : G[A][i]) cout << " " << s;
        }
        cout << "\n";
    }
}

size_t commonPrefix(const Alt& a, const Alt& b) {
    size_t k = 0;
    while (k < a.size() && k < b.size() && a[k] == b[k]) k++;
    return k;
}

// Factor one group of A; returns true if something changed
bool factorOnce(const string& A) {
    vector<Alt>& alts = G[A];
    // Group alternatives by first symbol, pick the first group with 2+ members
    for (size_t i = 0; i < alts.size(); i++) {
        if (alts[i].empty() || alts[i][0] == EPS) continue;
        vector<size_t> group;
        for (size_t j = 0; j < alts.size(); j++)
            if (!alts[j].empty() && alts[j][0] == alts[i][0]) group.push_back(j);
        if (group.size() < 2) continue;

        // Longest prefix common to the whole group
        size_t len = alts[group[0]].size();
        for (size_t g : group) len = min(len, commonPrefix(alts[group[0]], alts[g]));
        Alt prefix(alts[group[0]].begin(), alts[group[0]].begin() + len);

        string B = A + "'";
        while (G.count(B)) B += "'";

        vector<Alt> newA, newB;
        for (size_t j = 0; j < alts.size(); j++) {
            if (find(group.begin(), group.end(), j) != group.end()) {
                Alt rest(alts[j].begin() + len, alts[j].end());
                if (rest.empty()) rest.push_back(EPS);
                newB.push_back(rest);
            } else newA.push_back(alts[j]);
        }
        Alt f = prefix; f.push_back(B);
        newA.insert(newA.begin(), f);

        G[A] = newA;
        G[B] = newB;
        order.insert(find(order.begin(), order.end(), A) + 1, B);
        return true;
    }
    return false;
}

int main() {
    cout << "Enter productions (END to finish):\n";
    readGrammar();
    if (order.empty()) { cout << "No grammar given.\n"; return 0; }

    cout << "\nGiven grammar:\n";
    printGrammar();

    // Repeat until no non-terminal has two alternatives with a common prefix
    bool changed = true;
    while (changed) {
        changed = false;
        vector<string> snapshot = order;
        for (const string& A : snapshot)
            while (factorOnce(A)) changed = true;
    }

    cout << "\nLeft factored grammar:\n";
    printGrammar();
}
