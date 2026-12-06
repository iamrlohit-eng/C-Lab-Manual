#include <stdio.h>
#define MAX 5

int queue[MAX], front = -1, rear = -1;

void enqueue() {
    int job;
    if (rear == MAX - 1) { printf("Queue Overflow! Printer queue is full.\n"); return; }
    printf("Enter print job ID: ");
    scanf("%d", &job);
    if (front == -1) front = 0;
    queue[++rear] = job;
    printf("Print job %d added to the queue.\n", job);
}

void dequeue() {
    if (front == -1 || front > rear) { printf("Queue Underflow! No print jobs.\n"); return; }
    printf("Processing print job: %d\n", queue[front++]);
    if (front > rear) front = rear = -1;
}

void display() {
    if (front == -1) { printf("No print jobs waiting in the queue.\n"); return; }
    printf("Print jobs waiting: ");
    for (int i = front; i <= rear; i++) printf("%d ", queue[i]);
    printf("\nNumber of print jobs waiting: %d\n", rear - front + 1);
}

int main() {
    int choice;
    do {
        printf("\n1.Add Job  2.Process Job  3.Display Waiting  4.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: enqueue(); break;
            case 2: dequeue(); break;
            case 3: display(); break;
            case 4: printf("Exiting Printer Queue.\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 4);
    return 0;
}