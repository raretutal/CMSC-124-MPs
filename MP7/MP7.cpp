#include <iostream>
#include <string>
#include <vector>

using namespace std;

/*
How this whole thingy works (same algorithms as MP 6, but evaluating):
- The input is split into tokens: integers, operators and parentheses.
- It works out the notation from the shape of the input. If the first token
  is an operator, it's prefix. If not and the last token is an operator,
  it's postfix. Anything else is infix.
- Instead of building strings, the stacks now hold integer values, and
  "combine" computes the result of one operation.
*/

struct Token {
    bool isNum;
    int value;   
    char sym;  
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

bool isDigit(char c) { 
    return c >= '0' && c <= '9'; 
}

bool isRightAssoc(char c) { 
    return c == '^'; 
}

bool isOpToken(const Token& t) { return !t.isNum && isOperator(t.sym); }

string mathErr = "";

// Apply one operator to two integers.
int combine(char op, int L, int R) {
    switch (op) {
        case '+': return L + R;
        case '-': return L - R;
        case '*': return L * R;
        case '/':
            if (R == 0) { if (mathErr == "") mathErr = "Division by zero"; return 0; }
            return L / R;
        case '%':
            if (R == 0) { if (mathErr == "") mathErr = "Division by zero"; return 0; }
            return L % R;
        case '^': {
            if (R < 0) { if (mathErr == "") mathErr = "Negative exponent"; return 0; }
            int result = 1;
            for (int i = 0; i < R; i++) result *= L;
            return result;
        }
    }
    return 0;
}

// Split the line into tokens
bool tokenize(const string& line, vector<Token>& tokens, string& err) {
    int i = 0, n = (int)line.length();
    while (i < n) {
        char c = line[i];
        if (c == ' ' || c == '\t' || c == '\r') {
            i++;
        } else if (isDigit(c)) {
            int v = 0;
            while (i < n && isDigit(line[i])) {
                v = v * 10 + (line[i] - '0');
                i++;
            }
            tokens.push_back({true, v, 0});
        } else if (isOperator(c) || c == '(' || c == ')') {
            tokens.push_back({false, 0, c});
            i++;
        } else {
            err = "Incorrect format"; 
            return false;
        }
    }
    return true;
}

// Shared checks for prefix/postfix: no parentheses and correct counts.
bool checkCounts(const vector<Token>& t, string& err) {
    int operands = 0, operators = 0;
    for (int i = 0; i < (int)t.size(); i++) {
        if (t[i].isNum) operands++;
        else if (isOperator(t[i].sym)) operators++;
        else { err = "Incorrect format"; return false; } 
    }
    if (operands < operators + 1) { err = "Missing operand"; return false; }
    if (operands > operators + 1) { err = "Missing operator"; return false; }
    return true;
}

// Postfix - scan left to right.
bool evalPostfix(const vector<Token>& t, int& result, string& err) {
    if (!checkCounts(t, err)) return false;
    vector<int> st;
    for (int i = 0; i < (int)t.size(); i++) {
        if (t[i].isNum) {
            st.push_back(t[i].value);
        } else {
            if (st.size() < 2) { err = "Incorrect format"; return false; }
            int R = st.back(); st.pop_back();
            int L = st.back(); st.pop_back();
            st.push_back(combine(t[i].sym, L, R));
        }
    }
    if (st.size() != 1) { err = "Incorrect format"; return false; }
    result = st.back();
    return true;
}

// Prefix - scan right to left
bool evalPrefix(const vector<Token>& t, int& result, string& err) {
    if (!checkCounts(t, err)) return false;
    vector<int> st;
    for (int i = (int)t.size() - 1; i >= 0; i--) {
        if (t[i].isNum) {
            st.push_back(t[i].value);
        } else {
            if (st.size() < 2) { err = "Incorrect format"; return false; }
            int L = st.back(); st.pop_back();
            int R = st.back(); st.pop_back();
            st.push_back(combine(t[i].sym, L, R));
        }
    }
    if (st.size() != 1) { err = "Incorrect format"; return false; }
    result = st.back();
    return true;
}

bool validateInfix(const vector<Token>& t, string& err) {
    bool expectOperand = true;   
    int depth = 0;
    for (int i = 0; i < (int)t.size(); i++) {
        if (t[i].isNum) {
            if (!expectOperand) { err = "Missing operator"; return false; }   
            expectOperand = false;
        } else if (t[i].sym == '(') {
            if (!expectOperand) { err = "Missing operator"; return false; }   
            depth++;
        } else if (t[i].sym == ')') {
            if (expectOperand) { err = "Missing operand"; return false; }     
            if (depth == 0) { err = "Missing operator"; return false; }       
            depth--;
        } else {
            if (expectOperand) { err = "Missing operand"; return false; }     
            expectOperand = true;
        }
    }
    if (expectOperand) { err = "Missing operand"; return false; }             
    if (depth != 0) { err = "Missing operator"; return false; }               
    return true;
}

void reduce(vector<char>& ops, vector<int>& vals) {
    char op = ops.back(); ops.pop_back();
    int R = vals.back(); vals.pop_back();
    int L = vals.back(); vals.pop_back();
    vals.push_back(combine(op, L, R));
}

bool evalInfix(const vector<Token>& t, int& result, string& err) {
    if (!validateInfix(t, err)) return false;
    vector<char> ops;
    vector<int> vals;
    for (int i = 0; i < (int)t.size(); i++) {
        if (t[i].isNum) {
            vals.push_back(t[i].value);
        } else if (t[i].sym == '(') {
            ops.push_back('(');
        } else if (t[i].sym == ')') {
            while (ops.back() != '(') reduce(ops, vals);
            ops.pop_back();  
        } else {
            char c = t[i].sym;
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
        vector<Token> tokens;
        string err = "";
        mathErr = "";
        int result = 0;
        bool ok;

        if (!tokenize(line, tokens, err)) {
            cout << "ERROR! " << err << "!\n";
            continue;
        }
        if (tokens.empty()) continue;

        if (isOpToken(tokens[0]))                         
            ok = evalPrefix(tokens, result, err);
        else if (isOpToken(tokens[tokens.size() - 1]))    
            ok = evalPostfix(tokens, result, err);
        else                                              
            ok = evalInfix(tokens, result, err);

        if (!ok) cout << "ERROR! " << err << "!\n";
        else if (mathErr != "") cout << "ERROR! " << mathErr << "!\n";
        else cout << result << "\n";
    }
    return 0;
}