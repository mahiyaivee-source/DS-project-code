#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8
#define MAX_TRAPS 20
#define MAX_COINS 10

typedef struct
{
    int r;
    int c;
} Pos;


char map[SIZE][SIZE];
int visited[SIZE][SIZE];

Pos traps[MAX_TRAPS];
int trapCount;

Pos coins[MAX_COINS];
int coinCount;

int playerR, playerC;
int treasureR, treasureC;
int lives, score, level, moves;

void clearScreen()
{
#ifdef _WIN32
    system(" cls");
#else
    system("clear");
#endif
}

/* Linear search: returns the index of (r, c) in arr, or -1 if not found */
int linearSearch(Pos arr[], int n, int r, int c) {
    int i;
    for (i = 0; i < n; i++) {
        if (arr[i].r == r && arr[i].c == c)
            return i;
    }
    return -1;
}


void removeAt(Pos arr[], int n, int index) {
    int i;
    for (i = index; i < n - 1; i++)
        arr[i] = arr[i + 1];
    n--;
}

void placeItems(char item, int count)
{
    int placed = 0;
    while (placed < count)

   {
        int r = rand() % SIZE;
        int c = rand() % SIZE;

        if (map[r][c] != '.') continue;
        if (r == 0 && c == 0) continue;

        if (item == '#' && ((r == 0 && c == 1) || (r == 1 && c == 0)))
         continue;

        map[r][c] = item;

        if (item == '$')

        {
            treasureR = r;
            treasureC = c;
        }

        else if (item == 'T')

        {
            traps[trapCount].r = r;
            traps[trapCount].c = c;
            trapCount++;
        }

        else if (item == 'C')

        {
            coins[coinCount].r = r;
            coins[coinCount].c = c;
            coinCount++;
        }
        placed++;
    }
}

void startLevel()

{
    int i, j, trapsToPlace;

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            map[i][j] = '.';
            visited[i][j] = 0;
        }
    }

    playerR = 0;
    playerC = 0;
    visited[0][0] = 1;
    moves = 0;
    trapCount = 0;
    coinCount = 0;

    trapsToPlace = 3 + level;

    if (trapsToPlace > MAX_TRAPS)

    trapsToPlace = MAX_TRAPS;

    placeItems('$', 1);
    placeItems('T', trapsToPlace);
    placeItems('#', 5);
    placeItems('C', 4);
}

void drawBoard()

{
    int i, j;

    printf("  === TREASURE HUNT ===\n  ");
    printf("Level: %d | Lives: %d | Score: %d | Moves: %d\n\n", level, lives, score, moves);

    for (i = 0; i < SIZE; i++) {

        for (j = 0; j < SIZE; j++) {

            if (i == playerR && j == playerC)
                printf(" P ");

            else if (map[i][j] == '#')
                printf(" # ");

            else if (linearSearch(coins, coinCount, i, j) != -1)
                printf(" C ");

            else if (visited[i][j])
                printf(" * ");

            else
                printf(" . ");
        }

        printf("\n");
    }

    printf("\nP = Player\n \n# = Wall\n \nC = coin\n \n* = Visited Cell\n\n");
    printf("Trap and treasure are hidden.\n\n");
    printf("Controls: W(up) A(left) S(down) D(right), Q = quit\n");

}


void giveClue()

{
    int dist = abs(playerR - treasureR) + abs(playerC - treasureC);

    if (dist <= 2)
    {
        printf("Clue: Very close to treasure!\n");
    }

    else if (dist <= 4)
    {
        printf("Clue: You are getting closer to the  treasure.\n");
    }

    else
        printf("Clue: The treasure is far away.\n");
}


int trapNearby()

{
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    int k;

    for (k = 0; k < 4; k++)
    {
        if (linearSearch(traps, trapCount, playerR + dr[k], playerC + dc[k]) != -1)
        return 1;
    }

    return 0;
}


int checkCell()
{
    int t, k;

    if (map[playerR][playerC] == '$')
{
        int bonus = 50 - moves;
        if (bonus < 10) bonus = 10;
        score += 50 + bonus;

        printf("\n*** Congratulations! You found the treasure! ***\n");
        printf("You earned %d points! ***\n", 50 + bonus);

        return 1;
}


    t = linearSearch(traps, trapCount, playerR, playerC);
    if (t != -1){
        lives--;
        removeAt(traps,trapCount, t);
        map[playerR][playerC] = '.';

        printf("\n**Oh no! You stepped on a trap!***\n");
        printf("One life lost! Remaining lives: %d\n", lives);

        if (lives <= 0) return 2;
        return 0;
    }


    k = linearSearch(coins, coinCount, playerR, playerC);
    if (k != -1)

    {
        score += 10;
        removeAt(coins, coinCount, k);
        map[playerR][playerC] = '.';

        printf("\n Awesome! You got a coin (+10 point)\n");
        return 0;
    }

    giveClue();

    if (trapNearby())
        printf("\n** Warning! There is a trap nearby.Move carefully! **\n");

    return 0;
}

int main()
{
    char input;
    int result;

    srand((unsigned int)time(NULL));

    lives = 3;
    score = 0;
    level = 1;
    startLevel();

    while (1)

  {
        clearScreen();
        drawBoard();

        printf("\nEnter your move: ");
        scanf(" %c", &input);

        if (input == 'q' || input == 'Q') {
            printf("Game over. Your Final score: %d\n", score);
            break;
        }

        int newR = playerR;
        int newC = playerC;

        if (input == 'w' || input == 'W')newR--;
        else if (input == 'a' || input == 'A') newC--;
        else if (input == 's' || input == 'S') newR++;
        else if (input == 'd' || input == 'D') newC++;
        else
        {
            continue;
        }


        if (newR < 0 || newR >= SIZE || newC < 0 || newC >= SIZE) {
            continue;
        }
        /* wall check */
        if (map[newR][newC] == '#') {
            continue;
        }

        playerR = newR;
        playerC = newC;

        visited[playerR][playerC] = 1;
        moves++;

        result = checkCell();

        if (result == 1)

        {
            level++;
            printf("Moving to the next level... Press Enter.\n");
            getchar();
            getchar();
            startLevel();
        }
        else if (result == 2)

        {
            clearScreen();
            drawBoard();
            printf("\nGAME OVER! Final score: %d\n", score);
            break;
        }
        else

        {
            printf("(Press Enter)\n");
            getchar();
            getchar();
        }
    }

    return 0;
}





