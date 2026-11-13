/*
Removed Left Recursion:

<expr> ::= <term><expr'>
<expr'> ::= +<term><expr'> | -<term><expr'> | e
<term> ::= <factor><term'>
<term'> ::= *<factor><term'> | /<factor><term'> | e
<factor> ::= (<expr>) | <digit>
<digit> ::= 0 | 1 | 2 | 3


*/

#include <iostream>
#include <string>

using namespace std;
bool parse_expr(const char*& s);

bool parse_factor(const char*& s) {
    if(*s >= '0' && *s <= '3'){
        s++;
        return true;
    }
    if (*s == '(') {
        s++;
        if(!parse_expr(s) || *s != ')') return false;

        s++;
        return true;
    }
    return false;
}

bool parse_term(const char*& s){
    if(!parse_factor(s)) return false;

    while(*s == '*' || *s == '/'){
        s++;
        if(!parse_factor(s)) return false;
    }
    return true;
}

bool parse_expr(const char*& s){
    if(!parse_term(s)) return false;
    
    while(*s == '+' || *s == '-'){
        s++;
        if(!parse_term(s)) return false;
    }
    return true;
}

bool is_valid(const std::string& input){
    const char* s = input.c_str();
    return parse_expr(s) && *s == '$' && *(s + 1) == '\0';
}

int main() {
    string input;
    cin >> input;
    
    cout << (is_valid(input)? "VALID" : "INVALID");

    return 0;
}

