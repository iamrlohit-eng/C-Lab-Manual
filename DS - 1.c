#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int bookID;
    char title[100], author[100], status[20];
    float price;
} *books;

int n = 0;

void create() {
    printf("Enter number of books: ");
    scanf("%d", &n);
    books = (struct Book *)malloc(n * sizeof(struct Book));
    if (!books) exit(1);

    for (int i = 0; i < n; i++) {
        printf("\nBook %d (ID, Title, Author, Price):\n", i + 1);
        scanf("%d %[^\n] %[^\n] %f", &books[i].bookID, books[i].title, books[i].author, &books[i].price);
        strcpy(books[i].status, "Available");
    }
    printf("Book records created successfully!\n");
}

void display() {
    if (n == 0) { printf("No book records available.\n"); return; }
    for (int i = 0; i < n; i++)
        printf("\nID: %d | Title: %s | Author: %s | Price: %.2f | Status: %s\n",
               books[i].bookID, books[i].title, books[i].author, books[i].price, books[i].status);
}

void search() {
    int id;
    printf("Enter Book ID to search: ");
    scanf("%d", &id);
    for (int i = 0; i < n; i++) {
        if (books[i].bookID == id) {
            printf("Found -> ID: %d | Title: %s | Author: %s | Price: %.2f | Status: %s\n",
                   books[i].bookID, books[i].title, books[i].author, books[i].price, books[i].status);
            return;
        }
    }
    printf("Book with ID %d not found.\n", id);
}

void issueBook() {
    int id;
    printf("Enter Book ID to issue: ");
    scanf("%d", &id);
    for (int i = 0; i < n; i++) {
        if (books[i].bookID == id) {
            if (strcmp(books[i].status, "Available") == 0) {
                strcpy(books[i].status, "Issued");
                printf("Book issued successfully.\n");
            } else {
                printf("Book is already issued.\n");
            }
            return;
        }
    }
    printf("Book not found.\n");
}

void returnBook() {
    int id;
    printf("Enter Book ID to return: ");
    scanf("%d", &id);
    for (int i = 0; i < n; i++) {
        if (books[i].bookID == id) {
            if (strcmp(books[i].status, "Issued") == 0) {
                strcpy(books[i].status, "Available");
                printf("Book returned successfully.\n");
            } else {
                printf("Book is already available.\n");
            }
            return;
        }
    }
    printf("Book not found.\n");
}

int main() {
    int choice;
    do {
        printf("\n1.Add  2.Display  3.Search  4.Issue  5.Return  6.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: create(); break;
            case 2: display(); break;
            case 3: search(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 6: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 6);
    free(books);
    return 0;
}