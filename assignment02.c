#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));

    int x = 1;                  // player position
    int step = 0;               // falling step
    int obstaclePos = rand() % 3;
    int score = 0;              // NEW: score
    int speed = 120;            // NEW: dynamic speed

    while (1) {

        // ---- INPUT (Improved Arrow Handling) ----
        if (_kbhit()) {
            char ch = getch();
            
            if (ch == -32 || ch == 224 || ch == 0) {   
                ch = getch();               // second byte is actual key

                if (ch == 75 && x > 0)      // LEFT
                    x--;

                else if (ch == 77 && x < 2) // RIGHT
                    x++;
            }
        }

        // ---- DRAW ----
        system("cls");

        printf("|--- --- ---|   Score: %d\n", score);

        for (int i = 0; i < 10; i++) {
            if (i == step) {

                if (obstaclePos == 0)
                    printf("| %c        |\n", 1);

                else if (obstaclePos == 1)
                    printf("|     %c    |\n", 1);

                else if (obstaclePos == 2)
                    printf("|        %c |\n", 1);

            } else {
                printf("|           |\n");
            }
        }

        // ---- PLAYER ----
        if (x == 0)
            printf("| %c        |\n", 6);
        else if (x == 1)
            printf("|     %c    |\n", 6);
        else
            printf("|        %c |\n", 6);

        // ---- COLLISION ----
        if (step == 9 && x == obstaclePos) {
            printf("\nGAME OVER!\n");
            printf("Final Score: %d\n", score);
            break;
        }

        Sleep(speed);   // NEW: dynamic speed

        // ---- falling step update ----
        step++;

        // ---- Reset obstacle ----
        if (step > 10) {
            step = 0;
            obstaclePos = rand() % 3;
            score++;            // NEW: +1 score
            if (speed > 40)     // NEW: difficulty increase
            speed -= 2;
        }
    }

    return 0;
}
        