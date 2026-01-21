#include <iostream>
using namespace std;

const int N = 9;

class Node {
public:
    int row;
    int col;
    Node* next;

    Node(int i, int j) {
        row = i;
        col = j;
        next = NULL;
    }
};

class Move {
public:
    int row;
    int col;
    int prev;

    Move(int r = 0, int c = 0, int p = 0) {
        row = r;
        col = c;
        prev = p;
    }
};

class Stack {
public:
    Move data[100];
    int top = -1;

    void push(Move m) {
        if (top < 99) {
            data[++top] = m;
        }
    }

    Move pop() {

        return data[top--];

    }

    bool empty() {
        if (top == -1) {
            return true;
        }
        return false;
    }

    void clear() {
        top = -1;
    }
};

bool readInt(int& x) {
    cin >> x;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }
    return true;
}

void clearScreen() {
    system("cls");
}


void printBoard(int board[N][N]) {
    cout << "\n   0 1 2   3 4 5   6 7 8\n";
    for (int i = 0; i < N; i++) {

        if (i % 3 == 0) {
            cout << "  ---------------------\n";
        }
        cout << i << " |";

        for (int j = 0; j < N; j++) {
            if (board[i][j] == 0) {
                cout << " _";
            }
            else {
                cout << " " << board[i][j];
            }
            if ((j + 1) % 3 == 0) {
                cout << " |";
            }
        }
        cout << endl;
    }
    cout << "  ---------------------\n";
}

bool isSafe(int board[N][N], int row, int col, int num) {
    for (int x = 0; x < N; x++) {
        if (board[row][x] == num || board[x][col] == num) {
            return false;
        }
    }

    int sr = row - row % 3;
    int sc = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[sr + i][sc + j] == num) {
                return false;
            }
        }
    }
    return true;
}

Node* emptyList(int board[N][N]) {
    Node* head = NULL;
    Node* tail = NULL;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i][j] == 0) {
                Node* n = new Node(i, j);
                if (head == NULL) {
                    head = tail = n;
                }
                else {
                    tail->next = n;
                    tail = n;
                }
            }
        }
    }
    return head;
}


bool solveSudoku(int board[N][N], Node* node) {
    if (node == NULL) {
        return true;
    }

    for (int num = 1; num <= 9; num++) {
        if (isSafe(board, node->row, node->col, num)) {
            board[node->row][node->col] = num;
            if (solveSudoku(board, node->next)) {
                return true;
            }
            board[node->row][node->col] = 0;
        }
    }
    return false;
}


void intro(int level) {
    clearScreen();
    cout << "====================================\n";
    cout << "        S U D O K U   G A M E\n";
    cout << "====================================\n";
    cout << "Rules:\n";
    cout << "Fill digits 1-9\n";
    cout << "No repetition in row, column or box\n\n";
    cout << "Controls:\n";
    cout << "U -> Undo\n";
    cout << "R -> Redo\n";
    cout << "H -> Hint\n";
    cout << "Q -> Quit\n\n";

    cout << "Hints Policy:\n";
    if (level == 1) {
        cout << "Easy  : Unlimited Hints \n";
    }
    else if (level == 2) {
        cout << "Medium: 5 Hints Only\n";
    }
    else {
        cout << "Hard  : 3 Hints Only\n";
    }

    cout << "====================================\n";
    cout << "Play smart & enjoy the game \n";
    system("pause");
}

void winScreen(int level, int moves, int wrong, int hints, int undoC, int redoC) {
    clearScreen();
    cout << "\n CONGRATULATIONS \n";
    cout << "You solved the Sudoku successfully!\n\n";

    cout << "========= GAME STATS =========\n";
    cout << "Difficulty     : ";
    if (level == 1) {
        cout << "Easy \n";
    }
    else if (level == 2) {
        cout << "Medium \n";
    }
    else {
        cout << "Hard \n";
    }

    cout << "Total Moves    : " << moves << endl;
    cout << "Wrong Attempts : " << wrong << endl;

    if (level == 1) {
        cout << "Hints Used     : Unlimited Mode\n";
    }
    else {
        cout << "Hints Used     : " << hints << endl;
    }
    cout << "Undo Used      : " << undoC << endl;
    cout << "Redo Used      : " << redoC << endl;
    cout << "==============================\n";

    if (wrong == 0) {
        cout << "Performance: Excellent \n";
    }
    else if (wrong <= 3) {
        cout << "Performance: Very Good \n";
    }
    else {
        cout << "Performance: Good \n";
    }

    system("pause");
}


void playGame(int board[N][N], int level) {

    int maxHints;
    int usedHints = 0;
    int totalMoves = 0;
    int wrongAttempts = 0;
    int undoCount = 0;
    int redoCount = 0;


    if (level == 1) {
        maxHints = -1;
    }
    else if (level == 2) {
        maxHints = 5;
    }
    else {
        maxHints = 3;
    }

    int solved[N][N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            solved[i][j] = board[i][j];
        }
    }

    Node* list = emptyList(solved);
    solveSudoku(solved, list);

    Stack undo, redo;

    while (true) {
        clearScreen();
        printBoard(board);

        cout << "\nEnter row col value (or U/R/H/Q): ";
        char ch;
        cin >> ch;

        if (ch == 'Q' || ch == 'q') {
            cout << "\n    Exit ^_^";
            cout << "\nShowing Solution(*__*)\n";
            printBoard(solved);
            system("pause");
            return;
        }

        if (ch == 'H' || ch == 'h') {
            if (maxHints != -1 && usedHints >= maxHints) {
                cout << "\n No hints left!\n";
                 system("pause");
                continue;
            }

            int r, c;
            cout << "Enter row and col for hint: ";
            while (!readInt(r) || !readInt(c)) {
                cout << "Invalid input. Try again: ";
            }

            board[r][c] = solved[r][c];
            usedHints++;
            //system("pause");
            continue;
        }

        if (ch == 'U' || ch == 'u') {
            if (!undo.empty()) {
                Move m = undo.pop();
                Move mv(m.row, m.col, board[m.row][m.col]);
                redo.push(mv);
                board[m.row][m.col] = m.prev;
                undoCount++;
            }
            continue;
        }

        if (ch == 'R' || ch == 'r') {
            if (!redo.empty()) {
                Move m = redo.pop();
                Move mv(m.row, m.col, board[m.row][m.col]);
                undo.push(mv);
                board[m.row][m.col] = m.prev;
                redoCount++;
            }
            continue;
        }

        int row = ch - '0';
        int col, val;

        while (!readInt(col) || !readInt(val)) {
            cout << "Invalid input! Enter again: ";
        }

        if (solved[row][col] != val) {
            wrongAttempts++;
            cout << "\n Wrong move! Try again.\n";
            system("pause");
        }
        else {
            Move m(row, col, board[row][col]);
            undo.push(m);
            redo.clear();
            board[row][col] = val;
            totalMoves++;
        }



        bool completed = true;
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (board[i][j] == 0) {
                    completed = false;
                }
            }
        }
        if (completed) break;

    }
    winScreen(level, totalMoves, wrongAttempts, usedHints, undoCount, redoCount);

}



// ---------------- MAIN ----------------
int main() {

    int easy[N][N] = {
        {5,3,0,0,7,0,0,0,0},
        {6,0,0,1,9,5,0,0,0},
        {0,9,8,0,0,0,0,6,0},
        {8,0,0,0,6,0,0,0,3},
        {4,0,0,8,0,3,0,0,1},
        {7,0,0,0,2,0,0,0,6},
        {0,6,0,0,0,0,2,8,0},
        {0,0,0,4,1,9,0,0,5},
        {0,0,0,0,8,0,0,7,9}
    };

    int medium[N][N] = {
        {0,0,0,6,0,0,4,0,0},
        {7,0,0,0,0,3,6,0,0},
        {0,0,0,0,9,1,0,8,0},
        {0,0,0,0,0,0,0,0,0},
        {0,5,0,1,8,0,0,0,3},
        {0,0,0,3,0,6,0,4,5},
        {0,4,0,2,0,0,0,6,0},
        {9,0,3,0,0,0,0,0,0},
        {0,2,0,0,0,0,1,0,0}
    };

    int hard[N][N] = {
        {0,0,0,0,0,0,0,0,0},
        {0,0,0,3,0,5,0,0,0},
        {0,0,0,0,7,0,0,0,9},
        {0,0,0,0,0,0,2,0,0},
        {0,8,0,0,0,0,0,4,0},
        {0,0,1,0,0,0,0,0,0},
        {3,0,0,0,6,0,0,0,0},
        {0,0,0,5,0,9,0,0,0},
        {0,0,0,0,0,0,0,0,0}
    };

    while (true) {
        clearScreen();
        int choice;
        while (true) {
            cout << "===== SUDOKU GAME =====\n";
            cout << "1. Start Game\n";
            cout << "2. Exit\n";

            if (!readInt(choice)) {
                cout << "Invalid input! Try again.\n";
                continue;
            }
            if (choice == 1 || choice == 2)
            {
                break;
            }
            cout << "Enter 1 or 2 only!\n";
        }

        if (choice == 2) {
            break;
        }


        clearScreen();

        int level;
        while (true) {
            cout << "Choose Difficulty:\n";
            cout << "1. Easy (^_^)\n";
            cout << "2. Medium (~_~)\n";
            cout << "3. Hard (-_-)\n";
            cout << "Choice: ";

            if (!readInt(level)) {
                cout << "Invalid input! Try again.\n";
                continue;
            }

            if (level >= 1 && level <= 3) {
                break;
            }

            cout << "Enter 1, 2 or 3 only!\n";
        }


        int board[N][N];

        if (level == 1) {
            for (int i = 0; i < N; i++) {
                for (int j = 0; j < N; j++) {
                    board[i][j] = easy[i][j];
                }
            }
        }

        else if (level == 2) {
            for (int i = 0; i < N; i++) {
                for (int j = 0; j < N; j++) {
                    board[i][j] = medium[i][j];
                }
            }
        }
        else {
            for (int i = 0; i < N; i++) {
                for (int j = 0; j < N; j++) {
                    board[i][j] = hard[i][j];
                }
            }
        }

        intro(level);

        playGame(board, level);
    }

    cout << "\nThanks for playing Sudoku\n";
    return 0;
}
