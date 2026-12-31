
#include <stdio.h>

#define SIZE 9

int board[SIZE][SIZE] = {
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},
    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},
    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9}
};

int is_safe(int row, int col, int num) {

    for (int i = 0; i < SIZE; i++) {

        if (board[row][i] == num)
            return 0;

        if (board[i][col] == num)
            return 0;
    }

    int start_row = (row / 3) * 3;
    int start_col = (col / 3) * 3;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board[start_row + i]
                     [start_col + j] == num)
                return 0;
        }
    }

    return 1;
}

int solve_sudoku() {

    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {

            if (board[row][col] == 0) {

                for (int num = 1; num <= 9; num++) {

                    if (is_safe(row, col, num)) {

                        board[row][col] = num;

                        if (solve_sudoku())
                            return 1;

                        // Backtrack if solution fails.
                        board[row][col] = 0;
                    }
                }

                return 0;
            }
        }
    }

    return 1;
}

void display_board() {

    printf("\n");

    for (int i = 0; i < SIZE; i++) {

        if (i % 3 == 0)
            printf("-------------------------\n");

        for (int j = 0; j < SIZE; j++) {

            if (j % 3 == 0)
                printf("| ");

            printf("%d ", board[i][j]);
        }

        printf("|\n");
    }

    printf("-------------------------\n");
}

int main() {

    printf("Original Sudoku:\n");
    display_board();

    if (solve_sudoku()) {

        printf("\nSolved Sudoku:\n");
        display_board();

    } else {

        printf("\nNo solution exists!\n");
    }

    return 0;
}
