#include <windows.h>                                // Header for windows interaction
#include <stdlib.h>                                 // Header for standard functions
#include <string.h>                                 // Header for string manipulation (windows.h also adds this)
#include <stdio.h>                                  // Header for reading and writing
#include <time.h>                                   // Header for time interaction
#include <conio.h>                                  // Header for console input/output

#define xSize       32
#define ySize       16
#define pipeCount   3
#define qKey        0x51                            // Windows virtual key code for 'Q'
#define GREEN       "\e[32m"                        // ANSI code for green output
#define YELLOW      "\e[33m"                        // ANSI code for yellow output
#define NC          "\e[0m"                         // ANSI code for uncolored output

typedef struct
{
    int x;
    int y;
}PIX;

PIX bird;
PIX pipes[3];
int score = 0;

void Draw();                                        // Function to draw the game board based on the object positions
void Pipes();                                       // Function to reset the pipes if they hit the end of the screen
void HitTest();                                     // Function to test for collisions with the floor or the pipes

void Draw()
{
    char buff[5000];                                // Variable to hold the buffer that will be drawn
    strcpy(buff, "\e[17A");                         // ANSI code to move the cursor up 17 lines

    for (int y = 0; y <= ySize; y++)                // Loop over each row
    {
        for (int x = 0; x <= xSize; x++)            // Loop over each column
        {
            if                                      // If it's a screen edge
            (
                y == 0 || y == ySize || x == 0 || x == xSize
            )
            {
                strcat(buff, NC "[]");              // Add '[]' to the buffer in white
                continue;                           // Move to the next column
            }

            for (int i = 0; i < pipeCount; i++)     // Loop over each pipe
            {
                if                                  // If it's the top or bottom pipe face
                (
                    pipes[i].x >= x -1 &&
                    pipes[i].x <= x +1 &&
                    (
                        pipes[i].y == y + 3 ||
                        pipes[i].y == y - 3
                    )
                )
                {
                    strcat(buff, GREEN "[]");       // Add '[]' to the buffer in green
                    goto bottom;                    // Skip the rest of the tests
                }
                else if                             // If it's the right angle of the bottom pipe
                (
                    pipes[i].x == x -1 &&
                    pipes[i].y == y - 4
                )
                {
                    strcat(buff, GREEN "]/");
                    goto bottom;
                }
                else if                             // If it's the center of the pipe
                (
                    pipes[i].x == x &&
                    (
                        pipes[i].y <= y -4 ||
                        pipes[i].y >= y +4
                    )
                )
                {
                    strcat(buff, GREEN "][");
                    goto bottom;
                }
                else if                             // If it's the left angle of the bottom pipe
                (
                    pipes[i].x == x +1 &&
                    pipes[i].y == y - 4
                )
                {
                    strcat(buff, GREEN "\\[");
                    goto bottom;
                }
                else if                             // If it's the right angle of the top pipe
                (
                    pipes[i].x == x -1 &&
                    pipes[i].y == y + 4
                )
                {
                    strcat(buff, GREEN "]\\");
                    goto bottom;
                }
                else if                             // If it's the left angle of the top pipe
                (
                    pipes[i].x == x +1 &&
                    pipes[i].y == y + 4
                )
                {
                    strcat(buff, GREEN "/[");
                    goto bottom;
                }
                else if                             // If it's the left side of the pipe
                (
                    pipes[i].x == x +1 &&
                    (
                        pipes[i].y <= y -5 ||
                        pipes[i].y >= y +5
                    )
                )
                {
                    strcat(buff, GREEN " [");
                    goto bottom;
                }
                else if                             // If it's the right side of the pipe
                (
                    pipes[i].x == x -1 &&
                    (
                        pipes[i].y <= y -5 ||
                        pipes[i].y >= y +5
                    )
                )
                {
                    strcat(buff, GREEN "] ");
                    goto bottom;
                }
            }

            // Draw the bird in yellow based on x,y offsets
            if
            (
                bird.y == y && bird.x == x
            )
            {
                strcat(buff, YELLOW ")>");
            }
            else if
            (
                bird.y == y &&
                bird.x == x +1
            )
            {
                strcat(buff, YELLOW "_(");
            }
            else if
            (
                bird.y == y &&
                bird.x == x +2)
            {
                strcat(buff, YELLOW " _");
            }
            else if
            (
                bird.y == y -1 &&
                bird.x == x
            )
            {
                strcat(buff, YELLOW ") ");
            }
            else if
            (
                bird.y == y -1 &&
                bird.x == x +1
            )
            {
                strcat(buff, YELLOW "__");
            }
            else if
            (
                bird.y == y -1 &&
                bird.x == x +2
            )
            {
                strcat(buff, YELLOW " \\");
            }
            else                                    // If it's none of the other parts
            {
                strcat(buff, NC "  ");
            }

            bottom:;                                // The point moved to with "goto bottom;"
        }

        strcat(buff, "\n");                         // Append a new line to the buffer
    }

    printf(buff);                                   // Write the buffer
}

void Pipes()
{
    for (int i = 0; i < pipeCount; i++)
    {
        if (pipes[i].x == -1)                       // If the pipe is off-screen
        {
            // If i = 0 then set pipes[i].x = pipes[2].x +15 else set pipes[i].x = pipes[i -1].x + 15
            // We do this so the distance between the pipes is always 15
            (i == 0) ? (pipes[i].x = pipes[2].x +15) : (pipes[i].x = pipes[i - 1].x +15);
            pipes[i].y = (rand()%7) +5;             // Set the pipe's y to a random number between 5 and 11
        }
    }
}

void HitTest()
{
    if (bird.y == 15)                               // If the bird is on the floor
    {
        printf("\e[1mGame Over! Your score: %d\e[0m\n", score);
        score = 0; // Reset the score
        Sleep(2000); // Sleep for 2 seconds before prompting to play again

        // Prompt for play again
        char playAgain;
        printf("Play again? (Y/N): ");

        fflush(stdin); // Clear input buffer
        playAgain=getchar();
        system("cls");
        if(playAgain == 'Y' || playAgain == 'y') {
            // Reset bird and pipes positions

           printf("Restarting the game again.....\n");
            bird.x = 10;
            bird.y = 10;
            for (int i = 0; i < pipeCount; i++)
            {
                pipes[i].x = 25 + 15 * i;
                pipes[i].y = (rand()%7) +5;

            }
        } else {
            printf("Exiting the game.....\n");

            exit(0); // Exit the program if not playing again
        }
    }

    for (int i = 0; i < pipeCount; i++)
    {
        /*
            The next 2 ifs are collision detection.
            With the 2 simple diagrams below A is the bird and B is the pipe
            A1  A2
             +--+
             |  |
             +--+
            A3
            B1  B2
             +--+
             |  |
             +--+
            B3
        */

        if (
            (bird.x -2 < pipes[i].x +2) &&          // A1 < B2
            (bird.x > pipes[i].x -2) &&             // A2 > B1
            (
                (bird.y < pipes[i].y -2) ||         // A3 < B3
                (bird.y > pipes[i].y +1)            // A3 > B3
            )
           )
        {
           printf("\e[1mGame Over! Your score: %d\e[0m\n", score);
        score = 0; // Reset the score
        Sleep(2000); // Sleep for 2 seconds before prompting to play again

        // Prompt for play again
        char playAgain;
        printf("Play again? (Y/N): ");

        fflush(stdin); // Clear input buffer
        playAgain=getchar();
        system("cls");
        if(playAgain == 'Y' || playAgain == 'y') {
            // Reset bird and pipes positions

           printf("Restarting the game again.....\n");
            bird.x = 10;
            bird.y = 10;
            for (int i = 0; i < pipeCount; i++)
            {
                pipes[i].x = 25 + 15 * i;
                pipes[i].y = (rand()%7) +5;

            }
        } else {
            printf("Exiting the game.....\n");

            exit(0); // Exit the program if not playing again
        }
        }
    }
}

int main()
{
    srand(time(NULL));
    char hello[3];
    int i;                             // Sets the seed for the random number generator to the current UNIX time stamp
    system("title \"Welcome to the game.\"");

    bird.x = 10;                                    // Set the bird's start position
    bird.y = 10;

    for (int i = 0; i < pipeCount; i++)
    {
        pipes[i].x = 25 + 15 * i;                   // Set the pipes x to be spaces 15 blocks apart
        pipes[i].y = (rand()%7) +5;                 // Set the pipes y to a random number between 5 and 11
    }

    printf("\e[1m \e[93m DO YOU WANT TO PLAY THIS GAME? \e[0m\n\n\n\n");
    printf("\e[105m     YES     \e[0m     or     \e[104m     NO     \e[0m \n\n\n\n\n ");
    printf("\e[1mIF YES PRESS\e[0m \e[3m\e[4m\e[95mYES\e[0m?\e[1m IF NO PRESS\e[0m \e[3m\e[4m\e[94mNO:\e[0m \n\n");

    for(i=0;i<1;i++)
    {


    scanf("%c",&hello[i]);

        if(hello[i]=='Y' || hello[i]=='y')
        {
       system("CLS");
        goto label;
        }

    else{
       system("CLS");

                    exit(0);
    }
    }


      label:
          printf("Press the \e[105menter\e[0m keyword to enter the game interface.\n\n\n");
getch();


      int frame=0;

                                        // Variable to hold the passed frames

    printf("Press\e[1m \e[104mUP\e[0m arrow to jump.\n");
      // List the controls

    for (int i = 0; i <= ySize; i++)                // Makes space for the game
    {
        printf("\n");
    }

    Draw();

    while (1)
    {
        if (GetAsyncKeyState(VK_UP))                // If the user is pressing the up arrow
        {
            bird.y -= 2;                            // Move the bird up 2 pixels
        }

        if (GetAsyncKeyState(qKey))                 // If the user is pressing Q
        {
            break;
        }

        if (frame == 2)                             // If it's the third frame
        {
            bird.y++;                               // Drop the bird by 1 pixel

            for (int i = 0; i < 3; i++)             // Move the pipes forwards
            {
                pipes[i].x--;
            }

            frame = 0;                               // Reset the frames

            for (int i = 0; i < pipeCount; i++) {
                if (pipes[i].x == bird.x) {
                    score++;
                }
            }
        }

        HitTest();                                  // Test for collisions

        Draw();                                     // Draw the game
        Pipes();                                    // Update the pipes

        frame++;
        Sleep(100);                                 // Wait 100 milliseconds (This may need to be tuned on faster and slower machines as -Os was enough to break it for me)
    }

    return 0;
}

