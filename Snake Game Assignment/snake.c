// Terminal Snake Game for Windows (no GUI)
// Compile: gcc snake.c -o snake.exe

#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define WIDTH 36
#define HEIGHT 18
#define MAX_LEN (WIDTH * HEIGHT)
#define SCORE_FILE "highscore.txt"

int snakeX[MAX_LEN], snakeY[MAX_LEN], length;
int foodX, foodY, score, highScore = 0;
int dirX, dirY, gameOver, paused, quitGame;

void setCursor(int x, int y) {
    COORD pos = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void showCursor(int show) {
    CONSOLE_CURSOR_INFO info = { 20, show };
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

int loadHighScore(void) {
    FILE *fp = fopen(SCORE_FILE, "r");
    int s = 0;
    if (fp) { if (fscanf(fp, "%d", &s) != 1 || s < 0) s = 0; fclose(fp); }
    return s;
}

void saveHighScore(int s) {
    FILE *fp = fopen(SCORE_FILE, "w");
    if (fp) { fprintf(fp, "%d\n", s); fclose(fp); }
}

void spawnFood(void) {
    int ok, i;
    if (length >= MAX_LEN) return;
    do {
        ok = 1;
        foodX = rand() % WIDTH;
        foodY = rand() % HEIGHT;
        for (i = 0; i < length; i++)
            if (snakeX[i] == foodX && snakeY[i] == foodY) { ok = 0; break; }
    } while (!ok);
}

void setup(void) {
    int i;
    length = 4;
    for (i = 0; i < length; i++) { snakeX[i] = WIDTH / 2 - i; snakeY[i] = HEIGHT / 2; }
    dirX = 1; dirY = 0;
    score = 0; gameOver = 0; paused = 0;
    spawnFood();
    system("cls");
}

void draw(void) {
    int x, y, i;
    setCursor(0, 0);
    printf("SNAKE GAME  |  Score: %-4d  High: %-4d\n", score, highScore);
    printf("+"); for (x = 0; x < WIDTH; x++) putchar('-'); printf("+\n");
    for (y = 0; y < HEIGHT; y++) {
        putchar('|');
        for (x = 0; x < WIDTH; x++) {
            char ch = ' ';
            if (x == foodX && y == foodY && length < MAX_LEN) ch = '*';
            for (i = 1; i < length; i++)
                if (snakeX[i] == x && snakeY[i] == y) { ch = 'o'; break; }
            if (snakeX[0] == x && snakeY[0] == y) ch = '@';
            putchar(ch);
        }
        printf("|\n");
    }
    printf("+"); for (x = 0; x < WIDTH; x++) putchar('-'); printf("+\n");
    if (length >= MAX_LEN) printf("YOU WIN! R: restart | Q: quit                   \n");
    else if (gameOver) printf("GAME OVER! R: restart | Q: quit                 \n");
    else if (paused) printf("PAUSED - P: resume | R: restart | Q: quit       \n");
    else printf("WASD/Arrows: move | P: pause | R: reset | Q: quit\n");
}

void input(void) {
    int nx = dirX, ny = dirY;
    while (_kbhit()) {
        int ch = _getch();
        if (ch == 0 || ch == 224) {
            ch = _getch();
            if (ch == 72) { nx = 0; ny = -1; }
            else if (ch == 80) { nx = 0; ny = 1; }
            else if (ch == 75) { nx = -1; ny = 0; }
            else if (ch == 77) { nx = 1; ny = 0; }
        } else if (ch == 'w' || ch == 'W') { nx = 0; ny = -1; }
        else if (ch == 's' || ch == 'S') { nx = 0; ny = 1; }
        else if (ch == 'a' || ch == 'A') { nx = -1; ny = 0; }
        else if (ch == 'd' || ch == 'D') { nx = 1; ny = 0; }
        else if (ch == 'p' || ch == 'P') { if (!gameOver) paused = !paused; }
        else if (ch == 'r' || ch == 'R') { setup(); return; }
        else if (ch == 'q' || ch == 'Q' || ch == 27) { quitGame = 1; return; }
    }
    if (!paused && !gameOver && !(nx == -dirX && ny == -dirY)) { dirX = nx; dirY = ny; }
}

void logic(void) {
    int i, nextX, nextY, ate;
    if (paused || gameOver || length >= MAX_LEN) return;
    nextX = snakeX[0] + dirX;
    nextY = snakeY[0] + dirY;
    if (nextX < 0 || nextX >= WIDTH || nextY < 0 || nextY >= HEIGHT) { gameOver = 1; return; }
    ate = (nextX == foodX && nextY == foodY);
    for (i = 0; i < (ate ? length : length - 1); i++)
        if (snakeX[i] == nextX && snakeY[i] == nextY) { gameOver = 1; return; }
    if (ate) length++;
    for (i = length - 1; i > 0; i--) { snakeX[i] = snakeX[i - 1]; snakeY[i] = snakeY[i - 1]; }
    snakeX[0] = nextX; snakeY[0] = nextY;
    if (ate) {
        score += 10;
        if (score > highScore) { highScore = score; saveHighScore(highScore); }
        spawnFood();
    }
}

int main(void) {
    srand((unsigned int)time(NULL));
    highScore = loadHighScore();
    showCursor(0);
    setup();
    while (!quitGame) {
        input();
        logic();
        draw();
        Sleep((DWORD)(score >= 240 ? 60 : 120 - score / 4));
    }
    showCursor(1);
    printf("\nFinal Score: %d (High Score: %d)\n", score, highScore);
    return 0;
}
