#include <stdio.h>
#define MAX 16

int stack[MAX], top = -1, i;

void push(int value) {
    if (top == MAX - 1) {
        printf("[OVERFLOW] Stack is full! Cannot push %d. (MAX=%d)\n", value, MAX);
        return;
    }
    stack[++top] = value;
    printf("Element %d pushed onto stack.\n", value);
}

void pop() {
    if (top == -1) { printf("[UNDERFLOW] Stack is empty!\n"); return; }
    printf("Element %d popped from stack.\n", stack[top--]);
}

void display() {
    if (top == -1) { printf("Stack Status: Empty (top = -1)\n"); return; }
    printf("\nTop Index: %d | Total Items: %d/%d\n", top, top + 1, MAX);
    for (i = top; i >= 0; i--)
        printf(" [%d] -> %d%s\n", i, stack[i], (i == top) ? " <-- TOP" : "");
}

int main() {
    int choice, val;
    while (1) {
        printf("\n1.Push  2.Pop  3.Display  4.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) break;
        switch (choice) {
            case 1: printf("Enter element: "); scanf("%d", &val); push(val); break;
            case 2: pop(); break;
            case 3: display(); break;
            case 4: printf("Exiting program.\n"); return 0;
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}