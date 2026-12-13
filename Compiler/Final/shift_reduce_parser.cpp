// LAB 9: Shift-reduce parser for a CFG
//
// Input: productions (symbols separated by spaces), END, then the token string.
//   E -> E + E | E * E | ( E ) | id
//   END
//   id + id * id
//
// Method: after each shift, look for a handle at the top of the stack (the
// longest production body that matches the top) and reduce it; repeat.
// Accept when the stack holds only the start symbol and input is empty.
#include <bits/stdc++.h>
using namespace std;

struct Prod { string lhs; vector<string> rhs; };
vector<Prod> P;
string startSym;

void readGrammar() {
    string line;
    while (getline(cin, line)) {
        if (line == "END") break;
        stringstream ss(line);
        string lhs, arrow, sym;
        if (!(ss >> lhs >> arrow)) continue;
        if (startSym.empty()) startSym = lhs;
        vector<string> alt;
        while (ss >> sym) {
            if (sym == "|") { P.push_back({lhs, alt}); alt.clear(); }
            else alt.push_back(sym);
        }
        P.push_back({lhs, alt});
    }
}

string join(const vector<string>& v, size_t from = 0) {
    string s;
    for (size_t i = from; i < v.size(); i++) s += v[i] + " ";
    return s;
}

// Index of the production whose body matches the longest top of the stack, or -1
int findHandle(const vector<string>& st) {
    int best = -1;
    size_t bestLen = 0;
    for (size_t p = 0; p < P.size(); p++) {
        const vector<string>& r = P[p].rhs;
        if (r.size() > st.size() || r.size() <= bestLen) continue;
        if (equal(r.begin(), r.end(), st.end() - r.size())) { best = p; bestLen = r.size(); }
    }
    return best;
}

int main() {
    cout << "Enter productions (END to finish), then the input string:\n";
    readGrammar();
    if (P.empty()) { cout << "No grammar given.\n"; return 0; }

    string line;
    while (getline(cin, line) && line.find_first_not_of(" \t") == string::npos) {}
    vector<string> input;
    stringstream ss(line);
    string tok;
    while (ss >> tok) input.push_back(tok);
    input.push_back("$");

    vector<string> st = {"$"};
    size_t ip = 0;
    cout << "\n" << left << setw(28) << "Stack" << setw(24) << "Input" << "Action\n";
    auto row = [&](const string& action) {
        cout << setw(28) << join(st) << setw(24) << join(input, ip) << action << "\n";
    };

    while (true) {
        // Reduce as long as a handle is on top of the stack
        int h;
        while ((h = findHandle(st)) != -1) {
            row("Reduce " + P[h].lhs + " -> " + join(P[h].rhs));
            st.resize(st.size() - P[h].rhs.size());
            st.push_back(P[h].lhs);
        }
        if (input[ip] == "$") {
            if (st.size() == 2 && st[1] == startSym) { row("Accept"); }
            else { row("Reject"); }
            break;
        }
        row("Shift " + input[ip]);
        st.push_back(input[ip++]);
    }
}
