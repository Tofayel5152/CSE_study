// LL(1) PARSER: store grammar, FIRST/FOLLOW, parsing table, string validation
// uppercase = non-terminal, '#' = epsilon.
// Input: n, then n productions, then the string to check.
//   5
//   E -> TX
//   X -> +TX | #
//   T -> FY
//   Y -> *FY | #
//   F -> (E) | i
//   i+i*i
#include <bits/stdc++.h>
using namespace std;

const char EPS = '#'; // epsilon
map<char, vector<string>> G;        // A -> list of alternatives
string order, terms;                // non-terminals in input order, terminals
map<char, set<char>> FIRST, FOLLOW;
map<char, map<char, string>> M;     // M[A][a] = production body

bool isNT(char c) { return isupper(c); }

// 1. Read and store the grammar
void readGrammar() {
    int n;
    string line;
    cin >> n;
    getline(cin, line);
    while (n--) {
        getline(cin, line);
        stringstream ss(line);
        char lhs;
        string arrow, alt;
        ss >> lhs >> arrow;
        if (!G.count(lhs)) order += lhs;
        while (ss >> alt)
            if (alt != "|") G[lhs].push_back(alt);
    }
    // Collect terminals
    for (auto& g : G)
        for (auto& alt : g.second)
            for (char c : alt)
                if (!isNT(c) && c != EPS && terms.find(c) == string::npos) terms += c;
    terms += '$';
}

// FIRST of a string of symbols
set<char> firstOf(const string& s) {
    set<char> res;
    for (char c : s) {
        if (c == EPS) continue;
        if (!isNT(c)) { res.insert(c); return res; }
        for (char t : FIRST[c]) if (t != EPS) res.insert(t);
        if (!FIRST[c].count(EPS)) return res;
    }
    res.insert(EPS);
    return res;
}

// 2. Compute FIRST and FOLLOW by repeating until nothing changes
void computeFirstFollow() {
    bool changed = true;
    while (changed) {
        changed = false;
        for (auto& g : G)
            for (auto& alt : g.second)
                for (char t : firstOf(alt))
                    if (FIRST[g.first].insert(t).second) changed = true;
    }
    FOLLOW[order[0]].insert('$');
    changed = true;
    while (changed) {
        changed = false;
        for (auto& g : G)
            for (auto& alt : g.second)
                for (size_t i = 0; i < alt.size(); i++) {
                    if (!isNT(alt[i])) continue;
                    set<char> f = firstOf(alt.substr(i + 1));
                    for (char t : f)
                        if (t != EPS && FOLLOW[alt[i]].insert(t).second) changed = true;
                    if (f.count(EPS))
                        for (char t : FOLLOW[g.first])
                            if (FOLLOW[alt[i]].insert(t).second) changed = true;
                }
    }
}

string setStr(const set<char>& s) {
    string r = "{ ";
    bool first = true;
    for (char c : s) { r += (first ? "" : ", "); r += c; first = false; }
    return r + " }";
}

void printGrammar() {
    cout << "STORED GRAMMAR\n";
    for (char A : order) {
        cout << A << " ->";
        for (size_t i = 0; i < G[A].size(); i++) cout << (i ? " | " : " ") << G[A][i];
        cout << "\n";
    }
}

void printFirstFollow() {
    cout << left << setw(15) << "Non-Terminal" << setw(20) << "FIRST" << "FOLLOW\n";
    for (char A : order)
        cout << setw(15) << A << setw(20) << setStr(FIRST[A]) << setStr(FOLLOW[A]) << "\n";
}

// 3. Fill the table; a cell with two different rules is a conflict
bool buildTable() {
    bool ll1 = true;
    auto add = [&](char A, char a, const string& alt) {
        if (M[A].count(a) && M[A][a] != alt) {
            cout << "Conflict at Table[" << A << ", " << a << "]: Multiple rules ("
                 << A << " -> " << M[A][a] << ", " << A << " -> " << alt << ")\n";
            ll1 = false;
        } else M[A][a] = alt;
    };
    for (char A : order)
        for (const string& alt : G[A]) {
            set<char> f = firstOf(alt);
            for (char a : f) if (a != EPS) add(A, a, alt);
            if (f.count(EPS))
                for (char b : FOLLOW[A]) add(A, b, alt); 
        }
    return ll1;
}

void printTable() {
    cout << left << setw(8) << "NT \\ T";
    for (char t : terms) cout << setw(12) << t;
    cout << "\n";
    for (char A : order) {
        cout << setw(8) << A;
        for (char t : terms)
            cout << setw(12) << (M[A].count(t) ? string(1, A) + " -> " + M[A][t] : "-");
        cout << "\n";
    }
}

// 4. Stack-based parsing of the input string
void parse(const string& w) {
    string st = string("$") + order[0], in = w + "$";   // top of stack = last char
    size_t ip = 0;
    bool ok = true;
    cout << "Input String: " << in << "\n";
    cout << left << setw(15) << "Stack" << setw(15) << "Input" << "Action\n";
    while (true) {
        cout << setw(15) << st << setw(15) << in.substr(ip);
        char X = st.back(), a = in[ip];
        if (X == '$' && a == '$') { cout << "ACCEPT\n"; break; }
        if (!isNT(X)) {
            if (X == a) { cout << "Match '" << a << "'\n"; st.pop_back(); ip++; }
            else { cout << "Error: expected '" << X << "'\n"; ok = false; break; }
        } else if (M[X].count(a)) {
            string body = M[X][a];
            cout << "Apply " << X << " -> " << body << "\n";
            st.pop_back();
            if (body != string(1, EPS)) st += string(body.rbegin(), body.rend());
        } else {
            cout << "Error: no entry M[" << X << ", " << a << "]\n";
            ok = false;
            break;
        }
    }
    cout << "Result: The string \"" << w << "\" is " << (ok ? "VALID" : "INVALID") << ".\n";
}

int main() {
    // here
    cout << "Enter n, the productions, then the string:\n";  // terminal I/O: delete this line for .txt mode
    //here

    //Here2
    // freopen("input.txt", "r", stdin);    // .txt I/O: remove the // from these two lines
    // freopen("output.txt", "w", stdout);
    //Here2

    readGrammar();
    cout << "1. Stored Grammar\n\n";
    printGrammar();

    computeFirstFollow();
    cout << "\n2. FIRST and FOLLOW Sets\n\n";
    printFirstFollow();

    cout << "\n3. LL(1) Parsing Table & Grammar Check\n\n";
    if (!buildTable()) {
        cout << "Grammar Status: NOT an LL(1) Grammar. Validation aborted.\n";
        return 0;
    }
    printTable();
    cout << "\nGrammar Status: Valid LL(1) Grammar (No conflicts detected).\n";

    string w;
    cin >> w;
    cout << "\n4. Input String Validation (Stack Trace)\n\n";
    parse(w);
}



/*
    To switch to .txt mode:
    Delete the prompt line between the two //here markers. Otherwise it would end up inside output.txt.
    Remove the // from the two freopen lines between the //Here2 markers.
    Put input.txt in the folder you run the program from, in the same format as the terminal input. The program creates output.txt there.
*/