#include <iostream>
#include <string>
#include <vector>

using namespace std;

/*
How this whole thingy works:
- It works out the notatoin from the shape of the input. If the first char
is an operator, then its a prefix. If not and the last character is an operator,
then it's postfix. Anything else is infix.
- Every sub-expression is stored inall three forms at once (in the struct Expr)
- The infix output only adds parenthesse where they're needed.
*/

struct Expr {
    string prefix, infix, postfix;
    int prec;
};

int precedence(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/' || c == '%') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}

bool isOperator(char c) { 
    return precedence(c) > 0; 
}

bool isOperand(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
}

bool isRightAssoc(char c) { return c == '^'; }

Expr makeOperand(char c) {
    string s(1, c);
    return {s, s, s, 4};
}

// Join a left and right sub-expression with an operator.
Expr combine(char op, const Expr& L, const Expr& R) {
    int p = precedence(op);
    string left = L.infix, right = R.infix;

    if (L.prec < p || (L.prec == p && isRightAssoc(op))) left = "(" + left + ")";
    if (R.prec < p || (R.prec == p && !isRightAssoc(op))) right = "(" + right + ")";

    Expr e;
    e.prefix  = string(1, op) + L.prefix + R.prefix;
    e.postfix = L.postfix + R.postfix + op;
    e.infix   = left + op + right;
    e.prec    = p;
    return e;
}

// Shared checks for prefix/postfix: valid characters and operand/operator counts.
bool checkCounts(const string& s, string& err) {
    int operands = 0, operators = 0;
    for (int i = 0; i < (int)s.length(); i++) {
        if (isOperand(s[i])) operands++;
        else if (isOperator(s[i])) operators++;
        else { err = "Incorrect format"; return false; }   // parentheses or junk
    }
    if (operands < operators + 1) { err = "Missing operand"; return false; }
    if (operands > operators + 1) { err = "Missing operator"; return false; }
    return true;
}

// Postfix: scan left to right.
bool parsePostfix(const string& s, Expr& result, string& err) {
    if (!checkCounts(s, err)) return false;
    vector<Expr> st;
    for (int i = 0; i < (int)s.length(); i++) {
        char c = s[i];
        if (isOperand(c)) {
            st.push_back(makeOperand(c));
        } else {
            if (st.size() < 2) { err = "Incorrect format"; return false; }
            Expr R = st.back(); st.pop_back();
            Expr L = st.back(); st.pop_back();
            st.push_back(combine(c, L, R));
        }
    }
    if (st.size() != 1) { err = "Incorrect format"; return false; }
    result = st.back();
    return true;
}

// Prefix: scan right to left; the first value popped is the LEFT operand.
bool parsePrefix(const string& s, Expr& result, string& err) {
    if (!checkCounts(s, err)) return false;
    vector<Expr> st;
    for (int i = (int)s.length() - 1; i >= 0; i--) {
        char c = s[i];
        if (isOperand(c)) {
            st.push_back(makeOperand(c));
        } else {
            if (st.size() < 2) { err = "Incorrect format"; return false; }
            Expr L = st.back(); st.pop_back();
            Expr R = st.back(); st.pop_back();
            st.push_back(combine(c, L, R));
        }
    }
    if (st.size() != 1) { err = "Incorrect format"; return false; }
    result = st.back();
    return true;
}

// Check that an infix expression is well formed before converting it.
bool validateInfix(const string& s, string& err) {
    bool expectOperand = true;   // true: next must be operand or '('
    int depth = 0;
    for (int i = 0; i < (int)s.length(); i++) {
        char c = s[i];
        if (isOperand(c)) {
            if (!expectOperand) { err = "Missing operator"; return false; } 
            expectOperand = false;
        } else if (c == '(') {
            if (!expectOperand) { err = "Missing operator"; return false; }  
            depth++;
        } else if (c == ')') {
            if (expectOperand) { err = "Missing operand"; return false; }    
            if (depth == 0) { err = "Missing operator"; return false; }      
            depth--;
        } else if (isOperator(c)) {
            if (expectOperand) { err = "Missing operand"; return false; }    
            expectOperand = true;
        } else {
            err = "Incorrect format";
            return false;
        }
    }
    if (expectOperand) { err = "Missing operand"; return false; }            
    if (depth != 0) { err = "Missing operator"; return false; }              
    return true;
}

// Pop one operator and two values, push the combined expression.
void reduce(vector<char>& ops, vector<Expr>& vals) {
    char op = ops.back(); ops.pop_back();
    Expr R = vals.back(); vals.pop_back();
    Expr L = vals.back(); vals.pop_back();
    vals.push_back(combine(op, L, R));
}

// Infix: two-stack method (operators and values).
bool parseInfix(const string& s, Expr& result, string& err) {
    if (!validateInfix(s, err)) return false;
    vector<char> ops;
    vector<Expr> vals;
    for (int i = 0; i < (int)s.length(); i++) {
        char c = s[i];
        if (isOperand(c)) {
            vals.push_back(makeOperand(c));
        } else if (c == '(') {
            ops.push_back(c);
        } else if (c == ')') {
            while (ops.back() != '(') reduce(ops, vals);
            ops.pop_back();   
        } else {
            
            while (!ops.empty() && ops.back() != '(' &&
                   (precedence(ops.back()) > precedence(c) ||
                    (precedence(ops.back()) == precedence(c) && !isRightAssoc(c)))) {
                reduce(ops, vals);
            }
            ops.push_back(c);
        }
    }
    while (!ops.empty()) reduce(ops, vals);
    result = vals.back();
    return true;
}

int main() { 
    string line;
    while (getline(cin, line)) {
        // Remove spaces, tabs and carriage returns.
        string s = "";
        for (int i = 0; i < (int)line.length(); i++) {
            if (line[i] != ' ' && line[i] != '\t' && line[i] != '\r') s += line[i];
        }
        if (s.empty()) continue;

        Expr result;
        string err;

        if (isOperator(s[0])) {                         
            if (parsePrefix(s, result, err)) {
                cout << "Infix is " << result.infix << "\n";
                cout << "Postfix is " << result.postfix << "\n";
            } else cout << "ERROR! " << err << "!\n";
        } else if (isOperator(s[s.length() - 1])) {     
            if (parsePostfix(s, result, err)) {
                cout << "Infix is " << result.infix << "\n";
                cout << "Prefix is " << result.prefix << "\n";
            } else cout << "ERROR! " << err << "!\n";
        } else {                                        
            if (parseInfix(s, result, err)) {
                cout << "Prefix is " << result.prefix << "\n";
                cout << "Postfix is " << result.postfix << "\n";
            } else cout << "ERROR! " << err << "!\n";
        }
    }
    return 0;
}