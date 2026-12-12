#include <stdio.h>
#include "pokemon.h"

int calculateDistance(Position p1, Position p2)
{
    int x = p1.x - p2.x;
    int y = p1.y - p2.y;

    // if the number is negative make it positive
    if (x < 0)
        x = x * -1;
    if (y < 0)
        y = y * -1;

    return x + y;
}

void printBoard(Player *player1, Player *player2)
{
    int i, j;
    int a = player1->currentIndex;
    int b = player2->currentIndex;

    printf("  0 1 2 3 4 5 6 7 8 9\n");

    for (i = 0; i < 10; i++)
    {
        printf("%d ", i);
        for (j = 0; j < 10; j++)
        {
            // j is x and i is y
            if (player1->position.x == j && player1->position.y == i)
                printf("1 ");
            else if (player2->position.x == j && player2->position.y == i)
                printf("2 ");
            else
                printf(". ");
        }
        printf("\n");
    }

    // name, hp, place and distance
    printf("1: %s HP %.0f/%.0f (%d,%d)\n", player1->Pokemons[a].name, player1->Pokemons[a].currentHP, player1->Pokemons[a].maxHP, player1->position.x, player1->position.y);
    printf("2: %s HP %.0f/%.0f (%d,%d)\n", player2->Pokemons[b].name, player2->Pokemons[b].currentHP, player2->Pokemons[b].maxHP, player2->position.x, player2->position.y);
    printf("Distance: %d\n", calculateDistance(player1->position, player2->position));
}
