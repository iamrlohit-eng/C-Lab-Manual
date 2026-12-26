#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SIZE 20

struct Part {
    char partNo[20], name[30], modelNo[20], desc[100];
    struct Part *next;
} *table[SIZE] = {NULL};

int hash(char key[]) {
    int sum = 0;
    for (int i = 0; key[i]; i++) sum += key[i];
    return sum % SIZE;
}

struct Part* findPart(char key[], int *idx) {
    for (int i = 0; i < SIZE; i++) {
        for (struct Part *p = table[i]; p; p = p->next) {
            if (!strcmp(p->partNo, key) || !strcmp(p->modelNo, key)) {
                *idx = i;
                return p;
            }
        }
    }
    return NULL;
}

void addPart() {
    struct Part *p = malloc(sizeof(struct Part));
    printf("Enter PartNo Name ModelNo Description: ");
    scanf("%s %s %s %[^\n]", p->partNo, p->name, p->modelNo, p->desc);
    int idx = hash(p->partNo);
    p->next = table[idx];
    table[idx] = p;
    printf("Part added.\n");
}

void searchPart() {
    char key[20]; int idx;
    printf("Enter PartNo or ModelNo: ");
    scanf("%s", key);
    struct Part *p = findPart(key, &idx);
    if (!p) printf("Part not found.\n");
    else printf("Found -> PartNo: %s | Name: %s | Model: %s | Desc: %s\n", p->partNo, p->name, p->modelNo, p->desc);
}

void removePart() {
    char key[20]; int idx;
    printf("Enter PartNo or ModelNo to remove: ");
    scanf("%s", key);
    struct Part *p = findPart(key, &idx), *prev = table[idx];
    if (!p) { printf("Part not found.\n"); return; }
    if (p == table[idx]) table[idx] = p->next;
    else {
        while (prev->next != p) prev = prev->next;
        prev->next = p->next;
    }
    free(p);
    printf("Part removed.\n");
}

int main() {
    int ch;
    while (1) {
        printf("\n1.Add Part 2.Remove Part 3.Search Part 4.Exit: ");
        scanf("%d", &ch);
        switch (ch) {
            case 1: addPart(); break;
            case 2: removePart(); break;
            case 3: searchPart(); break;
            case 4: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}
