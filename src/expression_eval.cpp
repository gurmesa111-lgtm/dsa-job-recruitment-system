#include "expression_eval.h"
#include "stack_undo_redo.h"
#include <cstdlib>
#include <cstring>
#include <iostream>

bool ExpressionEvaluator::isMatch(char open, char close) const {
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
}

int ExpressionEvaluator::precedence(char op) const {
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

bool ExpressionEvaluator::isOperator(char c) const {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

static bool isWordChar(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') || c == '.';
}

static void addToken(char out[], int& pos, const char* tok) {
    if (pos > 0) out[pos++] = ' ';
    for (int i = 0; tok[i] != '\0'; i++) {
        out[pos++] = tok[i];
    }
    out[pos] = '\0';
}

bool ExpressionEvaluator::areBracketsBalanced(const char* expr) const {
    if (expr == nullptr) return false;
    CharStack s;

    for (int i = 0; expr[i] != '\0'; i++) {
        char c = expr[i];
        if (c == '(' || c == '{' || c == '[') {
            if (!s.push(c)) return false;
        } else if (c == ')' || c == '}' || c == ']') {
            char open = '\0';
            if (!s.pop(open) || !isMatch(open, c)) return false;
        }
    }
    return s.isEmpty();
}

bool ExpressionEvaluator::infixToPostfix(const char* infix, char* postfixOut) const {
    if (!infix || !postfixOut || !areBracketsBalanced(infix)) return false;
    CharStack s;
    int pos = 0;
    postfixOut[0] = '\0';

    for (int i = 0; infix[i] != '\0';) {
        if (infix[i] == ' ') { i++; continue; }

        if (isWordChar(infix[i])) {
            char tok[30];
            int k = 0;
            while (infix[i] != '\0' && isWordChar(infix[i]) && k < 29) {
                tok[k++] = infix[i++];
            }
            tok[k] = '\0';
            addToken(postfixOut, pos, tok);
        } else if (infix[i] == '(') {
            if (!s.push('(')) return false;
            i++;
        } else if (infix[i] == ')') {
            char topCh = '\0';
            while (s.pop(topCh) && topCh != '(') {
                char opTok[2] = {topCh, '\0'};
                addToken(postfixOut, pos, opTok);
            }
            i++;
        } else if (isOperator(infix[i])) {
            char topCh = '\0';
            while (s.peek(topCh) && topCh != '(' && precedence(topCh) >= precedence(infix[i])) {
                s.pop(topCh);
                char opTok[2] = {topCh, '\0'};
                addToken(postfixOut, pos, opTok);
            }
            if (!s.push(infix[i])) return false;
            i++;
        } else {
            return false;
        }
    }

    char rem = '\0';
    while (s.pop(rem)) {
        char opTok[2] = {rem, '\0'};
        addToken(postfixOut, pos, opTok);
    }
    return pos > 0;
}

double ExpressionEvaluator::evaluatePostfix(const char* postfix, double gpa, int exp, int skillCount) const {
    if (postfix == nullptr) return 0.0;
    DoubleStack s;

    for (int i = 0; postfix[i] != '\0';) {
        if (postfix[i] == ' ') { i++; continue; }

        char tok[30];
        int k = 0;
        while (postfix[i] != '\0' && postfix[i] != ' ' && k < 29) {
            tok[k++] = postfix[i++];
        }
        tok[k] = '\0';

        if (k == 1 && isOperator(tok[0])) {
            double x = 0.0, y = 0.0;
            if (!s.pop(x) || !s.pop(y)) {
                std::cout << "Error: Invalid expression.\n";
                return 0.0;
            }
            if (tok[0] == '+') s.push(y + x);
            else if (tok[0] == '-') s.push(y - x);
            else if (tok[0] == '*') s.push(y * x);
            else if (tok[0] == '/') {
                if (x == 0.0) {
                    std::cout << "Error: Division by zero.\n";
                    return 0.0;
                }
                s.push(y / x);
            }
        } else {
            if (std::strcmp(tok, "gpa") == 0) s.push(gpa);
            else if (std::strcmp(tok, "exp") == 0) s.push(exp);
            else if (std::strcmp(tok, "skills") == 0) s.push(skillCount);
            else if (tok[0] >= '0' && tok[0] <= '9') s.push(std::atof(tok));
            else {
                std::cout << "Error: Unknown token " << tok << "\n";
                return 0.0;
            }
        }
    }

    double result = 0.0;
    if (!s.pop(result) || !s.isEmpty()) return 0.0;
    return result;
}

double ExpressionEvaluator::evaluateInfixFormula(const char* infix, double gpa, int exp, int skillCount) const {
    char postfix[256];
    if (!infixToPostfix(infix, postfix)) {
        std::cout << "Error: Invalid formula.\n";
        return 0.0;
    }
    return evaluatePostfix(postfix, gpa, exp, skillCount);
}
