#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX 100

char stack[MAX];
int top = -1;

void push(char c) { stack[++top] = c; }
char pop() { return stack[top--]; }

int priority(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/' || c == '%') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}

int match(char a, char b) {
    return (a == '(' && b == ')') || (a == '{' && b == '}') || (a == '[' && b == ']');
}

int validate(char exp[]) {
    int expectOperand = 1;
    top = -1;
    for (int i = 0; exp[i]; i++) {
        char c = exp[i];
        if (isspace(c)) continue;
        if (isalnum(c)) {
            if (!expectOperand) return 0;
            expectOperand = 0;
        } else if (c == '(' || c == '{' || c == '[') {
            if (!expectOperand) return 0;
            push(c);
        } else if (c == ')' || c == '}' || c == ']') {
            if (top == -1 || !match(pop(), c)) return 0;
            expectOperand = 0;
        } else if (strchr("+-*/%^", c)) {
            if (expectOperand) return 0;
            expectOperand = 1;
        } else return 0;
    }
    return top == -1 && !expectOperand;
}

void infixToPostfix(char exp[]) {
    char postfix[MAX];
    int j = 0;
    top = -1;
    for (int i = 0; exp[i]; i++) {
        char c = exp[i];
        if (isspace(c)) continue;
        if (isalnum(c)) postfix[j++] = c;
        else if (c == '(' || c == '{' || c == '[') push(c);
        else if (c == ')' || c == '}' || c == ']') {
            while (top != -1 && !strchr("({[", stack[top])) postfix[j++] = pop();
            pop();
        } else {
            while (top != -1 && !strchr("({[", stack[top]) && priority(stack[top]) >= priority(c))
                postfix[j++] = pop();
            push(c);
        }
    }
    while (top != -1) postfix[j++] = pop();
    postfix[j] = '\0';
    printf("Postfix Expression: %s\n", postfix);
}

int main() {
    char exp[MAX];
    printf("Enter infix expression: ");
    fgets(exp, MAX, stdin);
    if (validate(exp)) {
        printf("Expression is valid.\n");
        infixToPostfix(exp);
    } else {
        printf("Invalid expression!\n");
    }
    return 0;
}
