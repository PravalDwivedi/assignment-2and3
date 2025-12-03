#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));

    int x = 1;                   // player car lane (0,1,2)
    int step = 0;                // enemy car falling step
    int enemyPos = rand() % 3;   // enemy car lane
    int score = 0;               // score
    int speed = 120;             // falling speed

    while (1) {

        // ---- INPUT (FIXED) ----
        if (_kbhit()) {
            char ch = getch();

            // FIX: remove "|| ch == 0"
            if (ch == -32 || ch == 224) {
                ch = getch();

                if (ch == 75 && x > 0)      // LEFT arrow
                    x--;

                else if (ch == 77 && x < 2) // RIGHT arrow
                    x++;
            }
        }

        // ---- DRAW SCREEN ----
        system("cls");
        printf("|--- --- ---|   Score: %d\n", score);

        for (int i = 0; i < 10; i++) {
            if (i == step) {

                // Enemy Car (E)
                if (enemyPos == 0)
                    printf("| E        |\n");

                else if (enemyPos == 1)
                    printf("|     E    |\n");

                else
                    printf("|        E |\n");

            } else {
                printf("|           |\n");
            }
        }

        // ---- PLAYER CAR ----
        if (x == 0)
            printf("| C        |\n");
        else if (x == 1)
            printf("|     C    |\n");
        else
            printf("|        C |\n");

        // ---- COLLISION ----
        if (step == 10 && x == enemyPos) {
            printf("\nCRASH! GAME OVER!\n");
            printf("Final Score: %d\n", score);
            break;
        }

        Sleep(speed);

        // falling movement
        step++;

        // once enemy car reaches bottom → reset
        if (step > 10) {
            step = 0;
            enemyPos = rand() % 3;
            score++;        // survived = +1

            if (speed > 40)
                speed -= 2; // difficulty increase
        }
    }

    return 0;
}

 