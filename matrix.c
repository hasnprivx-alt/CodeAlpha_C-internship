#include <stdio.h>


void inputMatrix(int mat[3][3]) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            scanf("%d", &mat[i][j]);
        }
    }
}


void displayMatrix(int mat[3][3]) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}


void addMatrix(int a[3][3], int b[3][3], int sum[3][3]) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            sum[i][j] = a[i][j] + b[i][j];
        }
    }
}


void multiplyMatrix(int a[3][3], int b[3][3], int mul[3][3]) {
    int i, j, k;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            mul[i][j] = 0;
            for (k = 0; k < 3; k++) {
                mul[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}


void transposeMatrix(int mat[3][3], int trans[3][3]) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            trans[j][i] = mat[i][j];
        }
    }
}

int main() {
    int A[3][3], B[3][3], C[3][3];
    int choice, transposeChoice;
    int run = 1;

    printf("Enter elements of Matrix A (3x3):\n");
    inputMatrix(A);

    printf("\nEnter elements of Matrix B (3x3):\n");
    inputMatrix(B);

    while (run == 1) {
        printf("\n===== MENU =====\n");
        printf("1. Matrix Addition\n");
        printf("2. Matrix Multiplication\n");
        printf("3. Transpose\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addMatrix(A, B, C);
                printf("\nResult of Matrix Addition:\n");
                displayMatrix(C);
                break;

            case 2:
                multiplyMatrix(A, B, C);
                printf("\nResult of Matrix Multiplication:\n");
                displayMatrix(C);
                break;

            case 3:
                printf("\nWhich matrix do you want to transpose?\n");
                printf("1. Matrix A\n");
                printf("2. Matrix B\n");
                printf("Enter your choice: ");
                scanf("%d", &transposeChoice);

                if (transposeChoice == 1) {
                    transposeMatrix(A, C);
                    printf("\nTranspose of Matrix A:\n");
                    displayMatrix(C);
                } else if (transposeChoice == 2) {
                    transposeMatrix(B, C);
                    printf("\nTranspose of Matrix B:\n");
                    displayMatrix(C);
                } else {
                    printf("Invalid choice!\n");
                }
                break;

            case 4:
                run = 0;
                printf("Program exited successfully.\n");
                break;

            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}
