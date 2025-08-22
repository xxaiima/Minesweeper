#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define BOMBS 15

// Colour Code
void reset() { printf("\033[0m"); }
void purple() { printf("\033[1;35m"); }
void cyan() { printf("\033[1;36m"); }
void green() { printf("\033[1;32m"); }
void yellow() { printf("\033[1;33m"); }
void red() { printf("\033[1;31m"); }

void displayInfo()
{
    purple();
    printf("\n_________Welcome to the Robot Game__________\n\n");
    reset();
    printf("Reach the destination (W) without hitting bombs (*).\n");
    printf("Controls: w=UP, a=LEFT, s=DOWN, d=RIGHT\n");
    cyan();
    printf("R");
    reset();
    printf(" = Robot, ");
    yellow();
    printf("W");
    reset();
    printf(" = Win, ");
    red();
    printf("*");
    reset();
    printf(" = Bomb\n\n");
}

char structure[SIZE][SIZE];
int position[2];
int Dead, Win;

void Frame()
{
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            structure[i][j] = '-';

    structure[0][0] = 'R';
    position[0] = 0;
    position[1] = 0;
    structure[SIZE - 1][SIZE - 1] = 'W';

    // Random bombs
    srand(time(NULL));
    int placed = 0;
    while (placed < BOMBS)
    {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (structure[x][y] == '-' && !(x == 0 && y == 0) && !(x == SIZE - 1 && y == SIZE - 1))
        {
            structure[x][y] = '*';
            placed++;
        }
    }
    Dead = 0;
    Win = 0;
}

void displayStructure()
{
    system("cls");
    displayInfo();
    printf("\n");

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            char c = structure[i][j];
            if (c == '*' && !Dead)
                c = '-';
            switch (c)
            {
            case 'R':
                cyan();
                break;
            case 'W':
                yellow();
                break;
            case '*':
                red();
                break;
            default:
                reset();
                break;
            }
            printf(" %c ", c);
            reset();
        }
        printf("\n");
    }
}

int adjacentBombs(int x, int y)
{
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++)
        for (int j = y - 1; j <= y + 1; j++)
            if (i >= 0 && i < SIZE && j >= 0 && j < SIZE)
                if (structure[i][j] == '*')
                    count++;
    return count;
}

void input()
{
    char key;
    while (!Dead && !Win)
    {
        displayStructure();
        printf("\nHint: %d bombs nearby!\n", adjacentBombs(position[0], position[1]));
        printf("Move:\n");
        green();
        printf("w");
        reset();
        printf(" = UP, ");
        green();
        printf("a");
        reset();
        printf(" = LEFT, ");
        green();
        printf("s");
        reset();
        printf(" = DOWN, ");
        green();
        printf("d");
        reset();
        printf(" = RIGHT\n");
        printf("Enter your move: ");
        fflush(stdout);

        fflush(stdout);
        scanf(" %c", &key);

        int x = position[0], y = position[1];
        int newX = x, newY = y;

        if (key == 'w')
            newX--;
        else if (key == 's')
            newX++;
        else if (key == 'a')
            newY--;
        else if (key == 'd')
            newY++;

        if (newX < 0 || newX >= SIZE || newY < 0 || newY >= SIZE)
            continue;

        if (structure[newX][newY] == '*')
            Dead = 1;
        else if (structure[newX][newY] == 'W')
            Win = 1;

        structure[x][y] = '-';
        position[0] = newX;
        position[1] = newY;
        structure[newX][newY] = 'R';
        system("cls");
    }
}

int main()
{
    char choice;
    do
    {
        system("cls");
        displayInfo();
        Frame();
        input();
        displayStructure();

        if (Win)
            printf("\nYou Won! Play again? (y/n): ");
        else if (Dead)
            printf("\nYou Died! Try again? (y/n): ");
        scanf(" %c", &choice);

    } while (choice == 'y' || choice == 'Y');

    printf("\nThanks for playing!\n");
    return 0;
}
