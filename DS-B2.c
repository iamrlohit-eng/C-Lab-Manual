#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char usn[20], name[50], dept[20];
    int sem;
    struct Student *next;
} *head = NULL;

void create() {
    int n;
    printf("Enter number of students: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        struct Student *nn = malloc(sizeof(struct Student)), *temp = head;
        printf("Student %d (USN Name Sem Dept): ", i + 1);
        scanf("%s %s %d %s", nn->usn, nn->name, &nn->sem, nn->dept);
        nn->next = NULL;
        if (!head) head = nn;
        else {
            while (temp->next) temp = temp->next;
            temp->next = nn;
        }
    }
}

void display() {
    struct Student *t = head;
    if (!t) { printf("List is empty.\n"); return; }
    printf("\nUSN\t\tName\tSem\tDept\n");
    while (t) {
        printf("%s\t%s\t%d\t%s\n", t->usn, t->name, t->sem, t->dept);
        t = t->next;
    }
}

void displaySemester() {
    int sem, found = 0;
    struct Student *t = head;
    printf("Enter semester: ");
    scanf("%d", &sem);
    while (t) {
        if (t->sem == sem) {
            printf("%s | %s | %s\n", t->usn, t->name, t->dept);
            found = 1;
        }
        t = t->next;
    }
    if (!found) printf("No students found in semester %d.\n", sem);
}

void insertAfterName() {
    char target[50];
    struct Student *t = head;
    printf("Enter name after which to insert: ");
    scanf("%s", target);
    while (t && strcmp(t->name, target) != 0) t = t->next;
    if (!t) { printf("Student not found.\n"); return; }
    struct Student *nn = malloc(sizeof(struct Student));
    printf("New Student (USN Name Sem Dept): ");
    scanf("%s %s %d %s", nn->usn, nn->name, &nn->sem, nn->dept);
    nn->next = t->next;
    t->next = nn;
    printf("Inserted successfully.\n");
}

void deleteStudent() {
    char usn[20];
    struct Student *t = head, *prev = NULL;
    printf("Enter USN to delete: ");
    scanf("%s", usn);
    while (t && strcmp(t->usn, usn) != 0) { prev = t; t = t->next; }
    if (!t) { printf("Student not found.\n"); return; }
    if (!prev) head = t->next;
    else prev->next = t->next;
    free(t);
    printf("Deleted successfully.\n");
}

int main() {
    int ch;
    while (1) {
        printf("\n1.Create 2.Display 3.By Sem 4.Insert After 5.Delete 6.Exit: ");
        scanf("%d", &ch);
        switch (ch) {
            case 1: create(); break;
            case 2: display(); break;
            case 3: displaySemester(); break;
            case 4: insertAfterName(); break;
            case 5: deleteStudent(); break;
            case 6: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}
