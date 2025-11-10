#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 9
#define SRN 3

// ==== COLOR MACROS ====
#define COLOR_RESET "\033[0m"
#define COLOR_BLUE "\033[34m"
#define COLOR_GREEN "\033[32m"
#define COLOR_RED "\033[31m"
#define COLOR_YELLOW "\033[33m"

// ==== FUNCTION DECLARATIONS ====
void printGrid(int grid[N][N]);
int isSafe(int grid[N][N], int row, int col, int num);
int solveSudoku(int grid[N][N]);
void fillValues(int grid[N][N]);
void removeKDigits(int grid[N][N], int K);
void readSudoku(int grid[N][N]);
void saveSudoku(int grid[N][N], const char *filename);
void loadSudoku(int grid[N][N], const char *filename);
void giveHint(int grid[N][N]);
int chooseDifficulty(void);
int validatePuzzle(int grid[N][N]);

// ==== PRINT GRID ====
void printGrid(int grid[N][N]) {
    printf("\n");
    for (int i = 0; i < N; i++) {
        if (i % SRN == 0 && i != 0)
            printf(COLOR_YELLOW "---------------------\n" COLOR_RESET);
        for (int j = 0; j < N; j++) {
            if (j % SRN == 0 && j != 0) printf("| ");
            if (grid[i][j] == 0) printf(". ");
            else printf(COLOR_GREEN "%d " COLOR_RESET, grid[i][j]);
        }
        printf("\n");
    }
}

// ==== UTILITIES ====
int usedInRow(int grid[N][N], int row, int num) {
    for (int col = 0; col < N; col++)
        if (grid[row][col] == num) return 1;
    return 0;
}
int usedInCol(int grid[N][N], int col, int num) {
    for (int row = 0; row < N; row++)
        if (grid[row][col] == num) return 1;
    return 0;
}
int usedInBox(int grid[N][N], int boxStartRow, int boxStartCol, int num) {
    for (int r = 0; r < SRN; r++)
        for (int c = 0; c < SRN; c++)
            if (grid[r + boxStartRow][c + boxStartCol] == num) return 1;
    return 0;
}
int isSafe(int grid[N][N], int row, int col, int num) {
    return !usedInRow(grid, row, num) &&
           !usedInCol(grid, col, num) &&
           !usedInBox(grid, row - row % SRN, col - col % SRN, num);
}

// ==== FILL FUNCTIONS ====
void fillBox(int grid[N][N], int rowStart, int colStart) {
    int num, arr[N];
    for (int i = 0; i < N; i++) arr[i] = i + 1;
    for (int i = 8; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = arr[i]; arr[i] = arr[j]; arr[j] = tmp;
    }
    int idx = 0;
    for (int i = 0; i < SRN; i++)
        for (int j = 0; j < SRN; j++)
            grid[rowStart + i][colStart + j] = arr[idx++];
}
void fillDiagonal(int grid[N][N]) {
    for (int i = 0; i < N; i += SRN)
        fillBox(grid, i, i);
}
int fillRemaining(int grid[N][N], int i, int j) {
    if (j >= N && i < N - 1) { i++; j = 0; }
    if (i >= N && j >= N) return 1;
    if (i < SRN) {
        if (j < SRN) j = SRN;
    } else if (i < N - SRN) {
        if (j == (i / SRN) * SRN) j += SRN;
    } else {
        if (j == N - SRN) { i++; j = 0; if (i >= N) return 1; }
    }
    for (int num = 1; num <= N; num++) {
        if (isSafe(grid, i, j, num)) {
            grid[i][j] = num;
            if (fillRemaining(grid, i, j + 1)) return 1;
            grid[i][j] = 0;
        }
    }
    return 0;
}
void fillValues(int grid[N][N]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            grid[i][j] = 0;
    fillDiagonal(grid);
    fillRemaining(grid, 0, SRN);
}

// ==== SOLVER ====
int solveSudoku(int grid[N][N]) {
    int row = -1, col = -1, empty = 0;
    for (int r = 0; r < N && !empty; r++)
        for (int c = 0; c < N; c++)
            if (grid[r][c] == 0) { row = r; col = c; empty = 1; break; }
    if (!empty) return 1;
    for (int num = 1; num <= N; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;
            if (solveSudoku(grid)) return 1;
            grid[row][col] = 0;
        }
    }
    return 0;
}

// ==== FILE OPERATIONS ====
void saveSudoku(int grid[N][N], const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) { printf("Error saving file!\n"); return; }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            fprintf(fp, "%d ", grid[i][j]);
        fprintf(fp, "\n");
    }
    fclose(fp);
    printf(COLOR_GREEN "Puzzle saved to %s\n" COLOR_RESET, filename);
}
void loadSudoku(int grid[N][N], const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) { printf("Error loading file!\n"); return; }
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            fscanf(fp, "%d", &grid[i][j]);
    fclose(fp);
    printf(COLOR_GREEN "Puzzle loaded from %s\n" COLOR_RESET, filename);
}

// ==== VALIDATION ====
int validatePuzzle(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        int rowCheck[10] = {0}, colCheck[10] = {0};
        for (int j = 0; j < N; j++) {
            int valR = grid[i][j];
            int valC = grid[j][i];
            if (valR && rowCheck[valR]) return 0;
            if (valC && colCheck[valC]) return 0;
            rowCheck[valR] = 1;
            colCheck[valC] = 1;
        }
    }
    return 1;
}

// ==== REMOVE CELLS ====
void removeKDigits(int grid[N][N], int K) {
    while (K > 0) {
        int i = rand() % N, j = rand() % N;
        if (grid[i][j] != 0) {
            grid[i][j] = 0;
            K--;
        }
    }
}

// ==== INPUT ====
void readSudoku(int grid[N][N]) {
    printf("Enter 9 lines of Sudoku (0 or . for blank):\n");
    for (int i = 0; i < N; i++) {
        char line[64];
        fgets(line, sizeof(line), stdin);
        int col = 0;
        for (int pos = 0; line[pos] && col < N; pos++) {
            if (line[pos] >= '1' && line[pos] <= '9')
                grid[i][col++] = line[pos] - '0';
            else if (line[pos] == '.' || line[pos] == '0')
                grid[i][col++] = 0;
        }
    }
}

// ==== HINT ====
void giveHint(int grid[N][N]) {
    int temp[N][N];
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            temp[i][j] = grid[i][j];
    solveSudoku(temp);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] == 0) {
                printf("Hint: Cell (%d,%d) = %d\n", i + 1, j + 1, temp[i][j]);
                return;
            }
    printf("No hints available.\n");
}

// ==== DIFFICULTY ====
int chooseDifficulty() {
    int level;
    printf("Select Difficulty:\n1. Easy\n2. Medium\n3. Hard\nChoice: ");
    scanf("%d", &level);
    while (getchar() != '\n');
    switch (level) {
        case 1: return 35;
        case 2: return 45;
        case 3: return 55;
        default: return 45;
    }
}

// ==== MAIN ====
int main() {
    srand((unsigned)time(NULL));
    int choice, grid[N][N] = {0}, solution[N][N] = {0};
    int hasGenerated = 0;
    clock_t start, end;

    while (1) {
        printf("\n" COLOR_BLUE "==== Sudoku Generator & Solver ====\n" COLOR_RESET);
        printf("1. Generate a puzzle\n");
        printf("2. Solve puzzle (generated or custom)\n");
        printf("3. Load puzzle from file\n");
        printf("4. Save current puzzle\n");
        printf("5. Get a hint\n");
        printf("6. Exit\n");
        printf("Choose: ");
        if (scanf("%d", &choice) != 1) break;
        while (getchar() != '\n');

        if (choice == 1) {
            int K = chooseDifficulty();
            fillValues(grid);
            for (int i = 0; i < N; i++)
                for (int j = 0; j < N; j++)
                    solution[i][j] = grid[i][j];
            removeKDigits(grid, K);
            hasGenerated = 1;
            printf("\nGenerated puzzle:\n");
            printGrid(grid);
        } 
        else if (choice == 2) {
            int subChoice;
            if (hasGenerated) {
                printf("1. Solve last generated puzzle\n");
                printf("2. Enter a custom puzzle\nChoice: ");
                scanf("%d", &subChoice);
                while (getchar() != '\n');
            } else {
                printf("No puzzle generated yet. Enter your own.\n");
                subChoice = 2;
            }

            if (subChoice == 1 && hasGenerated) {
                int temp[N][N];
                for (int i = 0; i < N; i++)
                    for (int j = 0; j < N; j++)
                        temp[i][j] = grid[i][j];
                printf("\nSolving generated puzzle...\n");
                start = clock();
                solveSudoku(temp);
                end = clock();
                printGrid(temp);
                printf("Solved in %.3f seconds.\n", (double)(end - start) / CLOCKS_PER_SEC);
            } 
            else {
                readSudoku(grid);
                if (!validatePuzzle(grid)) {
                    printf(COLOR_RED "Invalid puzzle (duplicates found)\n" COLOR_RESET);
                    continue;
                }
                start = clock();
                if (solveSudoku(grid)) {
                    end = clock();
                    printf("\nSolved Sudoku:\n");
                    printGrid(grid);
                    printf("Solved in %.3f seconds.\n", (double)(end - start) / CLOCKS_PER_SEC);
                } else printf(COLOR_RED "No solution exists.\n" COLOR_RESET);
            }
        } 
        else if (choice == 3) {
            loadSudoku(grid, "sudoku.txt");
            hasGenerated = 1;
            printGrid(grid);
        } 
        else if (choice == 4) {
            saveSudoku(grid, "sudoku.txt");
        } 
        else if (choice == 5) {
            if (!hasGenerated) printf("Generate or load a puzzle first.\n");
            else giveHint(grid);
        } 
        else if (choice == 6) {
            printf("Goodbye!\n");
            break;
        } 
        else printf("Invalid choice!\n");
    }
    return 0;
}