#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

void printBoard(char* arr, int arrSize, int n);
void queens(char* arr, int n);
bool isSafe(int queenCol[], int row, int col);

int main() {
    int n;
    
    printf("Nth queens: ");
    scanf("%d", &n);

    char boardArr[n*n];
    for (int i = 0; i < n*n; i++) boardArr[i] = '.';
    
    queens(boardArr, n);
    
    printBoard(boardArr, n*n, n);

    printf("Enter any integral value to continue: \n");
    scanf("%d", &n);
    
    return 0;
}

void queens(char* arr, int n) {
    int s = 1;
    int row = 0;
    int queenCol[n];

    for (int i = 0; i < n; i++) queenCol[i] = -1;

    while (row >= 0) {
        queenCol[row]++;
        // Find the safe square on this row:
        while (queenCol[row] < n) {
            if (isSafe(queenCol, row, queenCol[row])) break;
            queenCol[row]++;
        }

        if (queenCol[row] < n) {
            arr[row*n+queenCol[row]] = 'Q'; // Mark the safe square as a queen
            row++; // Move forward
        } else { // A safe square doesn't exist on this row:
            queenCol[row] = -1;
            row--; // Back track
            if (row >= 0) arr[row*n+queenCol[row]] = '.'; // Mark the queen on this row as empty
        }

        // Reached nth row --> solution found. Back track to previous row and find more solutions.
        if (row == n) {
            printf("Solution %d\n", s);
            printBoard(arr, n*n, n);
            printf("\n");
            s++;
            row--; 
            if (row >= 0) arr[row*n+queenCol[row]] = '.'; 
        }
    }
}

bool isSafe(int queenCol[], int row, int col) {
    for (int i = 0; i < row; i++) {
        if (queenCol[i] == col) return false;                       // Column Check
        if (abs(queenCol[i] - col) == abs(i - row)) return false;   // Diagonal Check
    }
    return true;
}

void printBoard(char* arr, int arrSize, int n) {
    for (int i = 0; i < arrSize; i++) {
        printf(" %c ", arr[i]);
        if ((i+1) % n == 0) printf("\n");
    }
}