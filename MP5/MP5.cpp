/*
<expr> ::= +<num> | -<num> | <num>
<num> ::= <int> | <int>.<int>
<int> ::= <digit><int'>
<int'> ::= <digit><int'> | e
<digit> ::= 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9

*/

#include <iostream>
#include <string>

using namespace std;

bool parse_digit(const char*& s) {
    if (*s >= '0' && *s <= '9') {
        s++;
        return true;
    }
    return false;
}

bool parse_int(const char*& s) {
    if (!parse_digit(s)) return false;   

    while (*s >= '0' && *s <= '9') {     
        parse_digit(s);
    }
    return true;
}

bool parse_num(const char*& s) {
    if (!parse_int(s)) return false;     

    if (*s == '.') {                     
        s++;
        if (!parse_int(s)) return false;
    }
    return true;
}

bool parse_expr(const char*& s) {
    if (*s == '+' || *s == '-') {        
        s++;
    }
    return parse_num(s);
}

bool is_valid(const string& input) {
    const char* s = input.c_str();
    return parse_expr(s) && *s == '$' && *(s + 1) == '\0';
}

int main() {
    string input;
    cin >> input;

    cout << (is_valid(input) ? "VALID" : "INVALID");

    return 0;
}