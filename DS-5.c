#include <stdio.h>
#include <stdlib.h>

struct Node { int coeff, power; struct Node *next; };

struct Node* create() {
    struct Node *head = (struct Node*)malloc(sizeof(struct Node)), *temp, *newnode;
    int n;
    head->next = head; temp = head;
    printf("Enter number of terms: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        newnode = (struct Node*)malloc(sizeof(struct Node));
        printf("Enter coefficient and power: ");
        scanf("%d%d", &newnode->coeff, &newnode->power);
        newnode->next = head; temp->next = newnode; temp = newnode;
    }
    return head;
}

void display(struct Node *head) {
    struct Node *p = head->next;
    if (p == head) { printf("0"); return; }
    while (p != head) {
        printf("%dx^%d", p->coeff, p->power);
        p = p->next;
        if (p != head) printf(" + ");
    }
}

struct Node* add(struct Node *p1, struct Node *p2) {
    struct Node *sum = (struct Node*)malloc(sizeof(struct Node)), *p = p1->next, *q = p2->next, *newnode, *temp;
    sum->next = sum; temp = sum;
    while (p != p1 && q != p2) {
        newnode = (struct Node*)malloc(sizeof(struct Node));
        if (p->power == q->power) {
            newnode->coeff = p->coeff + q->coeff; newnode->power = p->power;
            p = p->next; q = q->next;
        } else if (p->power > q->power) {
            newnode->coeff = p->coeff; newnode->power = p->power; p = p->next;
        } else {
            newnode->coeff = q->coeff; newnode->power = q->power; q = q->next;
        }
        if (newnode->coeff != 0) { newnode->next = sum; temp->next = newnode; temp = newnode; }
        else free(newnode);
    }
    while (p != p1) {
        newnode = (struct Node*)malloc(sizeof(struct Node));
        newnode->coeff = p->coeff; newnode->power = p->power;
        newnode->next = sum; temp->next = newnode; temp = newnode; p = p->next;
    }
    while (q != p2) {
        newnode = (struct Node*)malloc(sizeof(struct Node));
        newnode->coeff = q->coeff; newnode->power = q->power;
        newnode->next = sum; temp->next = newnode; temp = newnode; q = q->next;
    }
    return sum;
}

int main() {
    struct Node *poly1, *poly2, *polysum;
    printf("\nEnter POLY1\n"); poly1 = create();
    printf("\nEnter POLY2\n"); poly2 = create();
    printf("\nPOLY1 = "); display(poly1);
    printf("\nPOLY2 = "); display(poly2);
    polysum = add(poly1, poly2);
    printf("\nPOLYSUM = "); display(polysum);
    return 0;
}