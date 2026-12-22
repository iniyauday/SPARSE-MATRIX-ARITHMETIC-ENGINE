/* Simple Sparse Matrix Program (3-tuple form)
   Each matrix is an array of rows: [row, col, value].
   Row 0 is the header: [total rows, total cols, number of non-zero]. */
#include <stdio.h>
#include <stdlib.h>

/* read a sparse matrix: enter non-zero elements in row-wise order */
int (*readMatrix(void))[3] {
    int n, m, nz, i;
    printf("Enter rows, cols, number of non-zero elements: ");
    scanf("%d %d %d", &n, &m, &nz);
    int (*s)[3] = malloc((nz + 1) * sizeof(int[3]));   /* dynamic array */
    s[0][0] = n; s[0][1] = m; s[0][2] = nz;
    printf("Enter row col value for each (row-wise order):\n");
    for (i = 1; i <= nz; i++)
        scanf("%d %d %d", &s[i][0], &s[i][1], &s[i][2]);
    return s;
}

void display(int s[][3]) {
    int i;
    printf("Row Col Val\n");
    for (i = 0; i <= s[0][2]; i++)
        printf("%3d %3d %3d\n", s[i][0], s[i][1], s[i][2]);
}

/* TRANSPOSE: go column by column, pick terms of that column */
int (*transpose(int a[][3]))[3] {
    int nz = a[0][2], c, i, k = 1;
    int (*t)[3] = malloc((nz + 1) * sizeof(int[3]));
    t[0][0] = a[0][1]; t[0][1] = a[0][0]; t[0][2] = nz;
    for (c = 0; c < a[0][1]; c++)
        for (i = 1; i <= nz; i++)
            if (a[i][1] == c) {
                t[k][0] = a[i][1];
                t[k][1] = a[i][0];
                t[k][2] = a[i][2];
                k++;
            }
    return t;
}

/* ADD: walk through both lists, smaller position goes first */
int (*add(int a[][3], int b[][3]))[3] {
    int i = 1, j = 1, k = 0;
    if (a[0][0] != b[0][0] || a[0][1] != b[0][1]) {
        printf("Cannot add: sizes are different\n");
        return NULL;
    }
    int (*c)[3] = malloc((a[0][2] + b[0][2] + 1) * sizeof(int[3]));
    c[0][0] = a[0][0]; c[0][1] = a[0][1];
    while (i <= a[0][2] && j <= b[0][2]) {
        if (a[i][0] < b[j][0] || (a[i][0] == b[j][0] && a[i][1] < b[j][1])) {
            k++; c[k][0] = a[i][0]; c[k][1] = a[i][1]; c[k][2] = a[i][2]; i++;
        } else if (b[j][0] < a[i][0] || (a[i][0] == b[j][0] && b[j][1] < a[i][1])) {
            k++; c[k][0] = b[j][0]; c[k][1] = b[j][1]; c[k][2] = b[j][2]; j++;
        } else {                                  /* same position: add values */
            int sum = a[i][2] + b[j][2];
            if (sum != 0) {
                k++; c[k][0] = a[i][0]; c[k][1] = a[i][1]; c[k][2] = sum;
            }
            i++; j++;
        }
    }
    while (i <= a[0][2]) { k++; c[k][0] = a[i][0]; c[k][1] = a[i][1]; c[k][2] = a[i][2]; i++; }
    while (j <= b[0][2]) { k++; c[k][0] = b[j][0]; c[k][1] = b[j][1]; c[k][2] = b[j][2]; j++; }
    c[0][2] = k;
    return c;
}

/* MULTIPLY: for every pair of terms where A's col == B's row,
   add the product into the result position (row of A, col of B) */
int (*multiply(int a[][3], int b[][3]))[3] {
    int i, j, p, k = 0, t, x;
    if (a[0][1] != b[0][0]) {
        printf("Cannot multiply: cols of A != rows of B\n");
        return NULL;
    }
    int (*c)[3] = malloc((a[0][2] * b[0][2] + 1) * sizeof(int[3]));
    c[0][0] = a[0][0]; c[0][1] = b[0][1];
    for (i = 1; i <= a[0][2]; i++)
        for (j = 1; j <= b[0][2]; j++)
            if (a[i][1] == b[j][0]) {
                int r = a[i][0], col = b[j][1], found = 0;
                for (p = 1; p <= k; p++)            /* already in result? */
                    if (c[p][0] == r && c[p][1] == col) {
                        c[p][2] += a[i][2] * b[j][2];
                        found = 1;
                        break;
                    }
                if (!found) {
                    k++;
                    c[k][0] = r; c[k][1] = col; c[k][2] = a[i][2] * b[j][2];
                }
            }
    /* sort result row-wise (bubble sort) */
    for (i = 1; i < k; i++)
        for (j = 1; j <= k - i; j++)
            if (c[j][0] > c[j+1][0] || (c[j][0] == c[j+1][0] && c[j][1] > c[j+1][1]))
                for (x = 0; x < 3; x++) {
                    t = c[j][x]; c[j][x] = c[j+1][x]; c[j+1][x] = t;
                }
    c[0][2] = k;
    return c;
}

int main(void) {
    int (*A)[3], (*B)[3], (*R)[3];

    printf("--- Matrix A ---\n");
    A = readMatrix();
    printf("--- Matrix B ---\n");
    B = readMatrix();

    printf("\nTranspose of A:\n");
    R = transpose(A);
    display(R);
    free(R);

    printf("\nA + B:\n");
    R = add(A, B);
    if (R != NULL) { display(R); free(R); }

    printf("\nA x B:\n");
    R = multiply(A, B);
    if (R != NULL) { display(R); free(R); }

    free(A);
    free(B);
    return 0;
}
