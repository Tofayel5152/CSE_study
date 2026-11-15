#include <bits/stdc++.h>
using namespace std;

// Index of a nonterminal = letter - 'A'  (A -> 0, B -> 1, ... Z -> 25)
vector<vector<string>> prod(26);
vector<vector<char>> FIRST(26), FOLLOW(26);
vector<char> nts;

bool isNonTerminal(char c) { return c >= 'A' && c <= 'Z'; }

// add c to v if it is not already there; return true if added
bool addOne(vector<char> &v, char c) {
    for (int i = 0; i < (int)v.size(); i++)
        if (v[i] == c) return false;
    v.push_back(c);
    return true;
}

// add every symbol of 'from' into 'to'; return true if 'to' grew
bool addAll(vector<char> &to, vector<char> from) {
    bool changed = false;
    for (int i = 0; i < (int)from.size(); i++)
        if (addOne(to, from[i])) changed = true;
    return changed;
}

// check if epsilon ('#') is in the set
bool hasEpsilon(vector<char> &v) {
    for (char c : v) {
        if (c == '#') return true;
    }
    return false;
}

void printSets(string name, vector<vector<char>> &S) {
    for (int i = 0; i < (int)nts.size(); i++) {
        char A = nts[i];
        cout << name << "(" << A << ") = { ";
        for (int j = 0; j < (int)S[A - 'A'].size(); j++) {
            if (j > 0) cout << ", ";
            cout << S[A - 'A'][j];
        }
        cout << " }\n";
    }
}

int main() {
    int n;
    cout << "Number of productions: ";
    cin >> n;
    cout << "Enter productions (e.g. E->E+T|T, use # for epsilon):\n";
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        char A = s[0];
        if (prod[A - 'A'].empty()) nts.push_back(A);
        string body = "";
        for (int j = 3; j <= (int)s.size(); j++) { 
            if (j == (int)s.size() || s[j] == '|') {
                prod[A - 'A'].push_back(body);
                body = "";
            } else body += s[j];
        }
    }

    // ---------- FIRST ----------
    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i < (int)nts.size(); i++) {
            int a = nts[i] - 'A';
            for (int k = 0; k < (int)prod[a].size(); k++) {
                string rhs = prod[a][k];
                if (rhs == "#") { // Explicit epsilon production
                    if (addOne(FIRST[a], '#')) changed = true;
                    continue;
                }
                
                bool allNullable = true;
                for (char X : rhs) {
                    if (!isNonTerminal(X)) {
                        if (addOne(FIRST[a], X)) changed = true;
                        allNullable = false;
                        break; // Terminal stops the epsilon chain
                    } else {
                        // Add FIRST[X] excluding '#'
                        for (char c : FIRST[X - 'A']) {
                            if (c != '#' && addOne(FIRST[a], c)) changed = true;
                        }
                        if (!hasEpsilon(FIRST[X - 'A'])) {
                            allNullable = false;
                            break; // Not nullable, stops the chain
                        }
                    }
                }
                if (allNullable) {
                    if (addOne(FIRST[a], '#')) changed = true;
                }
            }
        }
    }

    // ---------- FOLLOW ----------
    addOne(FOLLOW[nts[0] - 'A'], '$'); // Start symbol gets $
    changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i < (int)nts.size(); i++) {
            int a = nts[i] - 'A';
            for (int k = 0; k < (int)prod[a].size(); k++) {
                string rhs = prod[a][k];
                if (rhs == "#") continue;

                for (int j = 0; j < (int)rhs.size(); j++) {
                    if (!isNonTerminal(rhs[j])) continue;
                    int B = rhs[j] - 'A';
                    
                    bool nextAllNullable = true;
                    for (int m = j + 1; m < (int)rhs.size(); m++) {
                        char Y = rhs[m];
                        if (!isNonTerminal(Y)) {
                            if (addOne(FOLLOW[B], Y)) changed = true;
                            nextAllNullable = false;
                            break;
                        } else {
                            // Add FIRST[Y] excluding '#'
                            for (char c : FIRST[Y - 'A']) {
                                if (c != '#' && addOne(FOLLOW[B], c)) changed = true;
                            }
                            if (!hasEpsilon(FIRST[Y - 'A'])) {
                                nextAllNullable = false;
                                break;
                            }
                        }
                    }
                    // If everything following B can be epsilon (or B is the last symbol)
                    if (nextAllNullable) {
                        if (addAll(FOLLOW[B], FOLLOW[a])) changed = true;
                    }
                }
            }
        }
    }

    cout << "\n";
    printSets("FIRST", FIRST);
    cout << "\n";
    printSets("FOLLOW", FOLLOW);
    return 0;
}