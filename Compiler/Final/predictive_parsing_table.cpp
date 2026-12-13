// LAB 8: Predictive (LL(1)) parsing table using FIRST and FOLLOW
//
// Input: productions (symbols separated by spaces, '#' = epsilon), then END,
// then one or more token strings to parse (one per line, space separated).
//   E -> T E'
//   E' -> + T E' | #
//   T -> F T'
//   T' -> * F T' | #
//   F -> ( E ) | id
//   END
//   id + id * id
//   id + * id
#include <bits/stdc++.h>
using namespace std;

typedef vector<string> Alt;
const string EPS = "#";
map<string, vector<Alt>> G;
vector<string> order;
set<string> terminals;
map<string, set<string>> FIRST, FOLLOW;
map<string, map<string, Alt>> M;   // M[A][a] = production body

bool isNT(const string& s) { return G.count(s); }

string show(const string& A, const Alt& alt) {
    string s = A + " ->";
    for (const string& x : alt) s += " " + x;
    return s;
}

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
    for (auto& [A, alts] : G)
        for (auto& alt : alts)
            for (auto& s : alt)
                if (!isNT(s) && s != EPS) terminals.insert(s);
    terminals.insert("$");
}

set<string> firstOf(const Alt& seq) {
    set<string> res;
    for (const string& s : seq) {
        if (s == EPS) continue;
        if (!isNT(s)) { res.insert(s); return res; }
        for (const string& t : FIRST[s]) if (t != EPS) res.insert(t);
        if (!FIRST[s].count(EPS)) return res;
    }
    res.insert(EPS);
    return res;
}

void computeFirstFollow() {
    bool changed = true;
    while (changed) {
        changed = false;
        for (auto& [A, alts] : G)
            for (auto& alt : alts)
                for (const string& t : firstOf(alt))
                    if (FIRST[A].insert(t).second) changed = true;
    }
    FOLLOW[order[0]].insert("$");
    changed = true;
    while (changed) {
        changed = false;
        for (auto& [A, alts] : G)
            for (auto& alt : alts)
                for (size_t i = 0; i < alt.size(); i++) {
                    if (!isNT(alt[i])) continue;
                    set<string> f = firstOf(Alt(alt.begin() + i + 1, alt.end()));
                    for (const string& t : f)
                        if (t != EPS && FOLLOW[alt[i]].insert(t).second) changed = true;
                    if (f.count(EPS))
                        for (const string& t : FOLLOW[A])
                            if (FOLLOW[alt[i]].insert(t).second) changed = true;
                }
    }
}

// Returns false if the grammar is not LL(1)
bool buildTable() {
    bool ll1 = true;
    auto add = [&](const string& A, const string& a, const Alt& alt) {
        if (M[A].count(a) && M[A][a] != alt) {
            cout << "  Conflict at M[" << A << ", " << a << "]: "
                 << show(A, M[A][a]) << "  vs  " << show(A, alt) << "\n";
            ll1 = false;
        } else M[A][a] = alt;
    };
    for (const string& A : order)
        for (const Alt& alt : G[A]) {
            set<string> f = firstOf(alt);
            for (const string& a : f) if (a != EPS) add(A, a, alt);
            if (f.count(EPS))
                for (const string& b : FOLLOW[A]) add(A, b, alt);
        }
    return ll1;
}

void printSet(const string& name, map<string, set<string>>& S) {
    for (const string& A : order) {
        cout << "  " << name << "(" << A << ") = { ";
        bool first = true;
        for (const string& t : S[A]) { cout << (first ? "" : ", ") << t; first = false; }
        cout << " }\n";
    }
}

void printTable() {
    const int W = 16;
    cout << left << setw(6) << "";
    for (const string& t : terminals) cout << setw(W) << t;
    cout << "\n";
    for (const string& A : order) {
        cout << setw(6) << A;
        for (const string& t : terminals)
            cout << setw(W) << (M[A].count(t) ? show(A, M[A][t]) : "");
        cout << "\n";
    }
}

void parse(const string& line) {
    vector<string> input;
    stringstream ss(line);
    string tok;
    while (ss >> tok) input.push_back(tok);
    input.push_back("$");

    vector<string> st = {"$", order[0]};
    size_t ip = 0;
    cout << "\n==== Input: " << line << " ====\n";
    cout << left << setw(30) << "Stack" << setw(25) << "Input" << "Action\n";
    while (true) {
        string stk, in;
        for (const string& s : st) stk += s + " ";
        for (size_t i = ip; i < input.size(); i++) in += input[i] + " ";
        cout << setw(30) << stk << setw(25) << in;

        string X = st.back(), a = input[ip];
        if (X == "$" && a == "$") { cout << "Accept\n\nResult: ACCEPTED\n"; return; }
        if (!isNT(X)) {
            if (X == a) { cout << "Match " << a << "\n"; st.pop_back(); ip++; }
            else {
                cout << "Error: expected " << X << "\n";
                cout << "\nResult: REJECTED at token " << ip + 1 << " ('" << a << "')\n";
                return;
            }
        } else if (M[X].count(a)) {
            Alt body = M[X][a];
            cout << show(X, body) << "\n";
            st.pop_back();
            for (int i = (int)body.size() - 1; i >= 0; i--)
                if (body[i] != EPS) st.push_back(body[i]);
        } else {
            cout << "Error: no entry M[" << X << ", " << a << "]\n";
            cout << "\nResult: REJECTED at token " << ip + 1 << " ('" << a << "')\n";
            return;
        }
    }
}

int main() {
    cout << "Enter productions (END to finish), then the input strings (one per line):\n";
    readGrammar();
    if (order.empty()) { cout << "No grammar given.\n"; return 0; }
    computeFirstFollow();

    cout << "\nFIRST sets:\n";  printSet("FIRST", FIRST);
    cout << "\nFOLLOW sets:\n"; printSet("FOLLOW", FOLLOW);

    cout << "\nBuilding table...\n";
    bool ll1 = buildTable();
    cout << "\nPredictive parsing table:\n";
    printTable();
    if (!ll1) { cout << "\nGrammar is NOT LL(1).\n"; return 0; }
    cout << "\nGrammar is LL(1).\n";

    string line;
    while (getline(cin, line))
        if (line.find_first_not_of(" \t") != string::npos) parse(line);
}
