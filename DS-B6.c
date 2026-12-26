#include <stdio.h>
#include <string.h>
#define MAX 20

char city[MAX][30];
int graph[MAX][MAX], n;

int findCity(char name[]) {
    for (int i = 0; i < n; i++)
        if (!strcmp(city[i], name)) return i;
    return -1;
}

void createGraph() {
    printf("Enter number of cities: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("City %d: ", i + 1);
        scanf("%s", city[i]);
    }
    printf("Enter roads (1 = Yes, 0 = No):\n");
    for (int i = 0; i < n; i++) {
        graph[i][i] = 0;
        for (int j = i + 1; j < n; j++) {
            printf("Road between %s and %s? ", city[i], city[j]);
            scanf("%d", &graph[i][j]);
            graph[j][i] = graph[i][j];
        }
    }
}

void displayGraph() {
    printf("\nAdjacency Matrix:\n\t");
    for (int i = 0; i < n; i++) printf("%s\t", city[i]);
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("%s\t", city[i]);
        for (int j = 0; j < n; j++) printf("%d\t", graph[i][j]);
        printf("\n");
    }
}

void dfs(int v, int visited[], int print) {
    visited[v] = 1;
    if (print) printf("%s ", city[v]);
    for (int i = 0; i < n; i++)
        if (graph[v][i] && !visited[i]) dfs(i, visited, print);
}

void reachable() {
    char name[30]; int visited[MAX] = {0};
    printf("Enter starting city: ");
    scanf("%s", name);
    int v = findCity(name);
    if (v == -1) { printf("City not found.\n"); return; }
    printf("Reachable from %s: ", name);
    dfs(v, visited, 1);
    printf("\n");
}

void checkConnected() {
    char c1[30], c2[30]; int visited[MAX] = {0};
    printf("Enter two cities: ");
    scanf("%s %s", c1, c2);
    int u = findCity(c1), v = findCity(c2);
    if (u == -1 || v == -1) { printf("City not found.\n"); return; }
    dfs(u, visited, 0);
    printf(visited[v] ? "%s and %s are connected.\n" : "%s and %s are NOT connected.\n", c1, c2);
}

int main() {
    int ch;
    while (1) {
        printf("\n1.Create 2.Display 3.Reachable 4.Check Connection 5.Exit: ");
        scanf("%d", &ch);
        switch (ch) {
            case 1: createGraph(); break;
            case 2: displayGraph(); break;
            case 3: reachable(); break;
            case 4: checkConnected(); break;
            case 5: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}
