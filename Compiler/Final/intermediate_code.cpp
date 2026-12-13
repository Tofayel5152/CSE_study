// LAB 10: Intermediate code generation (three-address code)
//
// Input: an assignment statement, e.g.
//   a = b * - c + b * - c
//   x = ( a + b ) * ( c - d ) / e
//
// Output: three-address code, then the same code as quadruples and triples.
// Operators: + - * / ^ ( ), unary minus. Precedence: unary - > ^ > * / > + -
#include <bits/stdc++.h>
using namespace std;

struct Quad { string op, arg1, arg2, result; };
vector<Quad> code;
int tempCount = 0;

string newTemp() { return "t" + to_string(++tempCount); }

int prec(const string& op) {
    if (op == "uminus") return 4;
    if (op == "^") return 3;
    if (op == "*" || op == "/") return 2;
    if (op == "+" || op == "-") return 1;
    return 0;
}
bool rightAssoc(const string& op) { return op == "^" || op == "uminus"; }

vector<string> tokenize(const string& s) {
    vector<string> t;
    for (size_t i = 0; i < s.size();) {
        if (isspace(s[i])) { i++; continue; }
        if (isalnum(s[i]) || s[i] == '_' || s[i] == '.') {
            size_t j = i;
            while (j < s.size() && (isalnum(s[j]) || s[j] == '_' || s[j] == '.')) j++;
            t.push_back(s.substr(i, j - i));
            i = j;
        } else t.push_back(string(1, s[i++]));
    }
    return t;
}

// Pop one operator, emit its three-address instruction, push the result
void apply(vector<string>& vals, vector<string>& ops) {
    string op = ops.back(); ops.pop_back();
    string t = newTemp();
    if (op == "uminus") {
        string a = vals.back(); vals.pop_back();
        code.push_back({"uminus", a, "", t});
    } else {
        string b = vals.back(); vals.pop_back();
        string a = vals.back(); vals.pop_back();
        code.push_back({op, a, b, t});
    }
    vals.push_back(t);
}

string genExpr(const vector<string>& tok) {
    vector<string> vals, ops;
    bool expectOperand = true;
    for (const string& x : tok) {
        if (x == "(") { ops.push_back(x); expectOperand = true; }
        else if (x == ")") {
            while (!ops.empty() && ops.back() != "(") apply(vals, ops);
            if (ops.empty()) throw runtime_error("unbalanced )");
            ops.pop_back();
            expectOperand = false;
        } else if (prec(x) > 0) {
            string op = (x == "-" && expectOperand) ? "uminus" : x;
            while (!ops.empty() && ops.back() != "(" &&
                   (prec(ops.back()) > prec(op) || (prec(ops.back()) == prec(op) && !rightAssoc(op))))
                apply(vals, ops);
            ops.push_back(op);
            expectOperand = true;
        } else { vals.push_back(x); expectOperand = false; }
    }
    while (!ops.empty()) {
        if (ops.back() == "(") throw runtime_error("unbalanced (");
        apply(vals, ops);
    }
    if (vals.size() != 1) throw runtime_error("invalid expression");
    return vals.back();
}

int main() {
    cout << "Enter an assignment (e.g. a = b * - c + b * - c):\n";
    string line;
    getline(cin, line);

    vector<string> tok = tokenize(line);
    string target;
    if (tok.size() > 2 && tok[1] == "=") {
        target = tok[0];
        tok.erase(tok.begin(), tok.begin() + 2);
    }

    try {
        string res = genExpr(tok);
        if (!target.empty()) code.push_back({"=", res, "", target});
    } catch (exception& e) {
        cout << "Error: " << e.what() << "\n";
        return 0;
    }

    cout << "\nThree-address code:\n";
    for (const Quad& q : code) {
        if (q.op == "=") cout << "  " << q.result << " = " << q.arg1 << "\n";
        else if (q.op == "uminus") cout << "  " << q.result << " = - " << q.arg1 << "\n";
        else cout << "  " << q.result << " = " << q.arg1 << " " << q.op << " " << q.arg2 << "\n";
    }

    cout << "\nQuadruples:\n" << left << setw(5) << "#" << setw(9) << "op"
         << setw(9) << "arg1" << setw(9) << "arg2" << "result\n";
    for (size_t i = 0; i < code.size(); i++)
        cout << setw(5) << i << setw(9) << code[i].op << setw(9) << code[i].arg1
             << setw(9) << code[i].arg2 << code[i].result << "\n";

    // Triples: refer to earlier results by their position (i)
    map<string, int> pos;
    auto ref = [&](const string& a) { return pos.count(a) ? "(" + to_string(pos[a]) + ")" : a; };
    cout << "\nTriples:\n" << setw(5) << "#" << setw(9) << "op" << setw(9) << "arg1" << "arg2\n";
    for (size_t i = 0; i < code.size(); i++) {
        const Quad& q = code[i];
        string a1 = ref(q.arg1), a2 = ref(q.arg2);
        if (q.op == "=") { a2 = a1; a1 = q.result; }  // (=, target, value)
        cout << setw(5) << i << setw(9) << q.op << setw(9) << a1 << a2 << "\n";
        pos[q.result] = i;
    }
}
