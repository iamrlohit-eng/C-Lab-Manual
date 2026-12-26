#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SIZE 20

struct Emp {
    int no;
    char name[30], desig[30], dept[30];
    struct Emp *next;
} *table[SIZE] = {NULL};

int main() {
    int ch, no, found;
    char dept[30];
    struct Emp *e, *prev;

    while (1) {
        printf("\n1.Add 2.Search 3.Delete 4.Display by Dept 5.Exit: ");
        if (scanf("%d", &ch) != 1 || ch == 5) break;

        if (ch >= 1 && ch <= 3) {
            printf("Enter Emp No: ");
            scanf("%d", &no);
            prev = NULL;
            e = table[no % SIZE];
            while (e && e->no != no) { prev = e; e = e->next; }
        }

        switch (ch) {
            case 1:
                if (e) { printf("Duplicate emp-no!\n"); break; }
                e = malloc(sizeof(struct Emp));
                e->no = no;
                printf("Enter Name Designation Dept: ");
                scanf("%s %s %s", e->name, e->desig, e->dept);
                e->next = table[no % SIZE];
                table[no % SIZE] = e;
                printf("Employee added.\n");
                break;
            case 2:
                if (!e) printf("Not found.\n");
                else printf("No: %d | Name: %s | Desig: %s | Dept: %s\n", e->no, e->name, e->desig, e->dept);
                break;
            case 3:
                if (!e) printf("Not found.\n");
                else {
                    if (!prev) table[no % SIZE] = e->next;
                    else prev->next = e->next;
                    free(e);
                    printf("Deleted.\n");
                }
                break;
            case 4:
                printf("Enter Department: ");
                scanf("%s", dept);
                found = 0;
                for (int i = 0; i < SIZE; i++)
                    for (e = table[i]; e; e = e->next)
                        if (!strcmp(e->dept, dept)) {
                            printf("No: %d | Name: %s | Desig: %s\n", e->no, e->name, e->desig);
                            found = 1;
                        }
                if (!found) printf("No employees found.\n");
                break;
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}
