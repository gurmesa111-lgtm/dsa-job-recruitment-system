#pragma once

// Chapter 4: Balanced Brackets, Infix-to-Postfix Converter & Formula Evaluator
class ExpressionEvaluator {
private:
    bool isMatch(char open, char close) const;
    int precedence(char op) const;
    bool isOperator(char c) const;

public:
    bool areBracketsBalanced(const char* expr) const;
    bool infixToPostfix(const char* infix, char* postfixOut) const;
    double evaluatePostfix(const char* postfix, double gpa, int exp, int skillCount) const;
    double evaluateInfixFormula(const char* infix, double gpa, int exp, int skillCount) const;
};
