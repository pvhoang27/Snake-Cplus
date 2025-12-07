#include <iostream>
#include <conio.h> // Ð? dùng _kbhit() và _getch()
#include <windows.h> // Ð? dùng Sleep()

using namespace std;

// --- CÁC BI?N TOÀN C?C ---
bool gameOver;
const int width = 20;
const int height = 20;
int x, y, fruitX, fruitY, score;

// M?ng luu v? trí thân r?n (t?i da 100 d?t)
int tailX[100], tailY[100];
int nTail; // Chi?u dài hi?n t?i c?a thân r?n

enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
eDirection dir;

// --- HÀM KH?I T?O ---
void Setup() {
    gameOver = false;
    dir = STOP;
    x = width / 2;
    y = height / 2;
    fruitX = rand() % width;
    fruitY = rand() % height;
    score = 0;
    nTail = 0; // Ban d?u r?n chua có duôi
}

// --- HÀM V? MÀN HÌNH ---
void Draw() {
    system("cls"); // Xóa màn hình cu (trên Windows)

    // 1. V? tu?ng trên
    for (int i = 0; i < width + 2; i++) cout << "#";
    cout << endl;

    // 2. V? thân b?n d?
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            
            // V? tu?ng trái
            if (j == 0) cout << "#";

            if (i == y && j == x)
                cout << "O"; // Ð?u r?n
            else if (i == fruitY && j == fruitX)
                cout << "F"; // Con m?i
            else {
                // Ki?m tra xem t?a d? này có ph?i thân r?n không
                bool print = false;
                for (int k = 0; k < nTail; k++) {
                    if (tailX[k] == j && tailY[k] == i) {
                        cout << "o"; // Thân r?n
                        print = true;
                    }
                }
                if (!print) cout << " ";
            }

            // V? tu?ng ph?i
            if (j == width - 1) cout << "#";
        }
        cout << endl;
    }

    // 3. V? tu?ng du?i
    for (int i = 0; i < width + 2; i++) cout << "#";
    cout << endl;

    cout << "Score: " << score << endl;
    cout << "Use W, A, S, D to move. Press X to quit." << endl;
}

// --- HÀM NH?P LI?U T? BÀN PHÍM ---
void Input() {
    if (_kbhit()) { // N?u có phím du?c nh?n
        switch (_getch()) {
            case 'a': dir = LEFT; break;
            case 'd': dir = RIGHT; break;
            case 'w': dir = UP; break;
            case 's': dir = DOWN; break;
            case 'x': gameOver = true; break;
        }
    }
}

// --- HÀM X? LÝ LOGIC GAME ---
void Logic() {
    // 1. X? lý thân r?n di theo d?u (Thu?t toán khó nh?t bài)
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;
    
    tailX[0] = x; // Ð?t d?u tiên c?a thân th? ch? cái d?u cu
    tailY[0] = y;
    
    for (int i = 1; i < nTail; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    // 2. Di chuy?n d?u r?n
    switch (dir) {
        case LEFT:  x--; break;
        case RIGHT: x++; break;
        case UP:    y--; break;
        case DOWN:  y++; break;
        default: break;
    }

    // 3. Ki?m tra va ch?m tu?ng (Game Over)
    // N?u mu?n r?n di xuyên tu?ng thì s?a do?n này
    if (x >= width || x < 0 || y >= height || y < 0)
        gameOver = true;

    // 4. Ki?m tra c?n vào thân mình
    for (int i = 0; i < nTail; i++)
        if (tailX[i] == x && tailY[i] == y)
            gameOver = true;

    // 5. An m?i
    if (x == fruitX && y == fruitY) {
        score += 10;
        
        // Sinh m?i m?i ng?u nhiên
        fruitX = rand() % width;
        fruitY = rand() % height;
        
        nTail++; // R?n dài ra
    }
}

int main() {
    Setup();
    while (!gameOver) {
        Draw();
        Input();
        Logic();
        Sleep(50); // T?c d? game (càng nh? càng nhanh)
    }
    
    // Khi thua game
    system("cls");
    cout << "GAME OVER!" << endl;
    cout << "Final Score: " << score << endl;
    system("pause");
    
    return 0;
}
