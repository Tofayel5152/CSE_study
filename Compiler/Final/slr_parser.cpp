// SLR Parser: LR(0) item sets, SLR ACTION/GOTO table, and parsing
//
// Input: productions (symbols separated by spaces, '#' = epsilon), then END,
// then one or more token strings to parse (one per line, space separated).
//   S -> C C
//   C -> c C | d
//   END
//   c d d
//   c d
//
// Steps:
//   1. Augment the grammar with S' -> S.
//   2. Build the canonical collection of LR(0) items using CLOSURE and GOTO.
//   3. Fill the SLR table: shift on terminals after the dot, reduce A -> x.
//      on every terminal in FOLLOW(A), accept on S' -> S. with $.
//   4. Parse each input with a stack of states, printing every step.
#include <bits/stdc++.h>
using namespace std;

const string EPS = "#";

struct Prod { string lhs; vector<string> rhs; };
vector<Prod> P;                       // P[0] is the augmented production
vector<string> nonterms, terms;       // in first-appearance order
set<string> NT;
map<string, set<string>> FIRST, FOLLOW;

typedef pair<int, int> Item;          // (production number, dot position)
typedef set<Item> State;
vector<State> states;
map<pair<int, string>, int> GOTO_;    // transitions between states
map<pair<int, string>, string> ACTION;

string prodStr(int p) {
    string s = P[p].lhs + " ->";
    if (P[p].rhs.empty()) s += " " + EPS;
    for (const string& x : P[p].rhs) s += " " + x;
    return s;
}

void readGrammar() {
    vector<pair<string, vector<string>>> raw;
    string line;
    while (getline(cin, line)) {
        if (line == "END") break;
        stringstream ss(line);
        string lhs, arrow, sym;
        if (!(ss >> lhs >> arrow)) continue;
        if (!NT.count(lhs)) { NT.insert(lhs); nonterms.push_back(lhs); }
        vector<string> alt;
        while (ss >> sym) {
            if (sym == "|") { raw.push_back({lhs, alt}); alt.clear(); }
            else if (sym != EPS) alt.push_back(sym);   // epsilon = empty body
        }
        raw.push_back({lhs, alt});
    }
    string start = nonterms[0], aug = start + "'";
    P.push_back({aug, {start}});
    for (auto& r : raw) P.push_back({r.first, r.second});
    for (auto& p : P)
        for (auto& s : p.rhs)
            if (!NT.count(s) && s != aug && find(terms.begin(), terms.end(), s) == terms.end())
                terms.push_back(s);
    terms.push_back("$");
}

void computeFirstFollow() {
    bool changed = true;
    while (changed) {
        changed = false;
        for (size_t p = 1; p < P.size(); p++) {
            const string& A = P[p].lhs;
            bool allEps = true;
            for (const string& s : P[p].rhs) {
                set<string> f = NT.count(s) ? FIRST[s] : set<string>{s};
                for (const string& t : f)
                    if (t != EPS && FIRST[A].insert(t).second) changed = true;
                if (!f.count(EPS)) { allEps = false; break; }
            }
            if (allEps && FIRST[A].insert(EPS).second) changed = true;
        }
    }
    FOLLOW[nonterms[0]].insert("$");
    changed = true;
    while (changed) {
        changed = false;
        for (size_t p = 1; p < P.size(); p++) {
            const vector<string>& r = P[p].rhs;
            for (size_t i = 0; i < r.size(); i++) {
                if (!NT.count(r[i])) continue;
                bool restEps = true;
                for (size_t j = i + 1; j < r.size() && restEps; j++) {
                    set<string> f = NT.count(r[j]) ? FIRST[r[j]] : set<string>{r[j]};
                    for (const string& t : f)
                        if (t != EPS && FOLLOW[r[i]].insert(t).second) changed = true;
                    restEps = f.count(EPS);
                }
                if (restEps)
                    for (const string& t : FOLLOW[P[p].lhs])
                        if (FOLLOW[r[i]].insert(t).second) changed = true;
            }
        }
    }
}

State closure(State I) {
    bool changed = true;
    while (changed) {
        changed = false;
        for (Item it : vector<Item>(I.begin(), I.end())) {
            const vector<string>& r = P[it.first].rhs;
            if (it.second < (int)r.size() && NT.count(r[it.second]))
                for (size_t q = 0; q < P.size(); q++)
                    if (P[q].lhs == r[it.second] && I.insert({(int)q, 0}).second) changed = true;
        }
    }
    return I;
}

State gotoOn(const State& I, const string& X) {
    State J;
    for (Item it : I) {
        const vector<string>& r = P[it.first].rhs;
        if (it.second < (int)r.size() && r[it.second] == X) J.insert({it.first, it.second + 1});
    }
    return J.empty() ? J : closure(J);
}

void buildStates() {
    states.push_back(closure({{0, 0}}));
    vector<string> symbols = nonterms;
    symbols.insert(symbols.end(), terms.begin(), terms.end() - 1);   // without $
    for (size_t i = 0; i < states.size(); i++)
        for (const string& X : symbols) {
            State J = gotoOn(states[i], X);
            if (J.empty()) continue;
            auto pos = find(states.begin(), states.end(), J);
            int j = pos - states.begin();
            if (pos == states.end()) states.push_back(J);
            GOTO_[{(int)i, X}] = j;
        }
}

// Returns false if the grammar is not SLR (table conflict)
bool buildTable() {
    bool ok = true;
    auto set_ = [&](int s, const string& a, const string& act) {
        auto key = make_pair(s, a);
        if (ACTION.count(key) && ACTION[key] != act) {
            cout << "  Conflict at ACTION[" << s << ", " << a << "]: "
                 << ACTION[key] << " vs " << act << "\n";
            ok = false;
        } else ACTION[key] = act;
    };
    for (size_t i = 0; i < states.size(); i++)
        for (Item it : states[i]) {
            const Prod& p = P[it.first];
            if (it.second < (int)p.rhs.size()) {
                const string& a = p.rhs[it.second];
                if (!NT.count(a)) set_(i, a, "s" + to_string(GOTO_[{(int)i, a}]));
            } else if (it.first == 0) set_(i, "$", "acc");
            else
                for (const string& a : FOLLOW[p.lhs]) set_(i, a, "r" + to_string(it.first));
        }
    return ok;
}

void printStates() {
    for (size_t i = 0; i < states.size(); i++) {
        cout << "I" << i << ":\n";
        for (Item it : states[i]) {
            const Prod& p = P[it.first];
            cout << "    " << p.lhs << " ->";
            for (int k = 0; k <= (int)p.rhs.size(); k++) {
                if (k == it.second) cout << " .";
                if (k < (int)p.rhs.size()) cout << " " << p.rhs[k];
            }
            cout << "\n";
        }
        for (auto& [key, j] : GOTO_)
            if (key.first == (int)i) cout << "    GOTO(I" << i << ", " << key.second << ") = I" << j << "\n";
    }
}

void printTable() {
    const int W = 7;
    cout << left << setw(W) << "State";
    for (const string& a : terms) cout << setw(W) << a;
    cout << "| ";
    for (const string& A : nonterms) cout << setw(W) << A;
    cout << "\n";
    for (size_t i = 0; i < states.size(); i++) {
        cout << setw(W) << i;
        for (const string& a : terms) {
            auto k = make_pair((int)i, a);
            cout << setw(W) << (ACTION.count(k) ? ACTION[k] : "");
        }
        cout << "| ";
        for (const string& A : nonterms) {
            auto k = make_pair((int)i, A);
            cout << setw(W) << (GOTO_.count(k) ? to_string(GOTO_[k]) : "");
        }
        cout << "\n";
    }
}

void parse(const string& line) {
    vector<string> input;
    stringstream ss(line);
    string tok;
    while (ss >> tok) input.push_back(tok);
    input.push_back("$");

    vector<string> st = {"0"};   // states and symbols alternate: 0 X 3 Y 5 ...
    size_t ip = 0;
    cout << "\n==== Input: " << line << " ====\n";
    cout << left << setw(30) << "Stack" << setw(22) << "Input" << "Action\n";
    while (true) {
        string stk, in;
        for (const string& s : st) stk += s + " ";
        for (size_t i = ip; i < input.size(); i++) in += input[i] + " ";
        cout << setw(30) << stk << setw(22) << in;

        int s = stoi(st.back());
        string a = input[ip];
        auto key = make_pair(s, a);
        if (!ACTION.count(key)) {
            cout << "Error: ACTION[" << s << ", " << a << "] is empty\n";
            cout << "\nResult: REJECTED at token " << ip + 1 << " ('" << a << "')\n";
            return;
        }
        string act = ACTION[key];
        if (act == "acc") { cout << "Accept\n\nResult: ACCEPTED\n"; return; }
        if (act[0] == 's') {
            cout << "Shift " << a << ", go to " << act.substr(1) << "\n";
            st.push_back(a);
            st.push_back(act.substr(1));
            ip++;
        } else {
            int p = stoi(act.substr(1));
            st.resize(st.size() - 2 * P[p].rhs.size());
            int g = GOTO_[{stoi(st.back()), P[p].lhs}];
            cout << "Reduce " << prodStr(p) << ", GOTO = " << g << "\n";
            st.push_back(P[p].lhs);
            st.push_back(to_string(g));
        }
    }
}

int main() {
    cout << "Enter productions (END to finish), then the input strings (one per line):\n";
    readGrammar();
    if (nonterms.empty()) { cout << "No grammar given.\n"; return 0; }

    cout << "\nAugmented grammar:\n";
    for (size_t p = 0; p < P.size(); p++) cout << "  " << p << ". " << prodStr(p) << "\n";

    computeFirstFollow();
    cout << "\nFOLLOW sets:\n";
    for (const string& A : nonterms) {
        cout << "  FOLLOW(" << A << ") = { ";
        bool first = true;
        for (const string& t : FOLLOW[A]) { cout << (first ? "" : ", ") << t; first = false; }
        cout << " }\n";
    }

    buildStates();
    cout << "\nCanonical collection of LR(0) items:\n";
    printStates();

    bool ok = buildTable();
    cout << "\nSLR parsing table (sN = shift to N, rN = reduce by N, acc = accept):\n";
    printTable();
    if (!ok) { cout << "\nGrammar is NOT SLR(1).\n"; return 0; }

    string line;
    while (getline(cin, line))
        if (line.find_first_not_of(" \t") != string::npos) parse(line);
}
