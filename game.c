#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

// attacker hits defender with move number m (1 to 4)
void doAttack(Player *attacker, Player *defender, int m, char summary[])
{
    int a = attacker->currentIndex;
    int d = defender->currentIndex;
    Move move = attacker->Pokemons[a].moves[m - 1];
    int distance = calculateDistance(attacker->position, defender->position);
    double atk = attacker->Pokemons[a].attack;
    double def = defender->Pokemons[d].defense;
    double effect1 = 1;
    double effect2 = 1;
    double stab = 1;
    double damage;
    int t;
    char number[20];

    if (distance > move.range)
    {
        printf("%s is out of range! (distance %d, range %d)\n", move.name, distance, move.range);
        addText(summary, move.name);
        addText(summary, " was out of range. ");
    }
    else
    {
        if (move.category == SPECIAL)
        {
            atk = attacker->Pokemons[a].spAtk;
            def = defender->Pokemons[d].spDef;
        }

        // effect of the move type on the defender types
        for (t = 0; t < 19; t++)
        {
            if (strcmp(move.type.effects[t].defName, defender->Pokemons[d].types[0].name) == 0)
                effect1 = move.type.effects[t].multiplier;
            if (strcmp(move.type.effects[t].defName, defender->Pokemons[d].types[1].name) == 0)
                effect2 = move.type.effects[t].multiplier;
        }

        if (strcmp(move.type.name, attacker->Pokemons[a].types[0].name) == 0)
            stab = 1.5;
        if (strcmp(move.type.name, attacker->Pokemons[a].types[1].name) == 0)
            stab = 1.5;

        damage = move.power * atk / def * effect1 * effect2 * stab;
        defender->Pokemons[d].currentHP = defender->Pokemons[d].currentHP - damage;
        printf("%s used %s (%d damage)\n", attacker->Pokemons[a].name, move.name, (int)damage);

        // write what happened in the summary
        addText(summary, attacker->Pokemons[a].name);
        addText(summary, " used ");
        addText(summary, move.name);
        addText(summary, " (");
        numberToText((int)damage, number);
        addText(summary, number);
        addText(summary, " damage). ");
    }
}

// 0 means the player is not attacking
void applyDamage(Player *player1, Player *player2, int move1, int move2, char summary[])
{
    // faster one first, same speed then player 1
    if (player1->Pokemons[player1->currentIndex].speed >= player2->Pokemons[player2->currentIndex].speed)
    {
        if (move1 != 0)
            doAttack(player1, player2, move1, summary);
        if (move2 != 0 && player2->Pokemons[player2->currentIndex].currentHP > 0)
            doAttack(player2, player1, move2, summary);
    }
    else
    {
        if (move2 != 0)
            doAttack(player2, player1, move2, summary);
        if (move1 != 0 && player1->Pokemons[player1->currentIndex].currentHP > 0)
            doAttack(player1, player2, move1, summary);
    }
}

// returns 1 to 4
int chooseMove(Player *player)
{
    int i, m;
    int a = player->currentIndex;

    do
    {
        for (i = 0; i < 4; i++)
            printf("%d - %s (range %d)\n", i + 1, player->Pokemons[a].moves[i].name, player->Pokemons[a].moves[i].range);
        printf("Please select a move: ");
        scanf("%d", &m);
    } while (m < 1 || m > 4);

    return m;
}

// returns the index 0 to 5
int choosePokemon(Player *player)
{
    int i, p;

    do
    {
        // only the ones still alive
        for (i = 0; i < 6; i++)
        {
            if (player->Pokemons[i].currentHP > 0)
                printf("%d - %s\n", i + 1, player->Pokemons[i].name);
        }
        printf("Please select a Pokemon to switch: ");
        scanf("%d", &p);
    } while (p < 1 || p > 6 || player->Pokemons[p - 1].currentHP <= 0);

    return p - 1;
}

Position chooseCell(Player *player, Player *other)
{
    Position cell;
    int ok = 0;

    while (ok == 0)
    {
        printf("Please enter target x and y: ");
        scanf("%d %d", &cell.x, &cell.y);

        if (cell.x < 0 || cell.x > 9 || cell.y < 0 || cell.y > 9)
            printf("This cell is outside the board\n");
        else if (cell.x == other->position.x && cell.y == other->position.y)
            printf("The other Pokemon is in this cell\n");
        else if (calculateDistance(player->position, cell) < 1 || calculateDistance(player->position, cell) > 3)
            printf("You can only move 1 to 3 cells\n");
        else
            ok = 1;
    }

    return cell;
}

// if the pokemon fainted take the first one still alive
void nextPokemon(Player *player, char summary[])
{
    int i;

    if (player->Pokemons[player->currentIndex].currentHP <= 0)
    {
        printf("%s fainted!\n", player->Pokemons[player->currentIndex].name);
        addText(summary, player->Pokemons[player->currentIndex].name);
        addText(summary, " fainted. ");
        for (i = 0; i < 6; i++)
        {
            if (player->Pokemons[i].currentHP > 0)
            {
                player->currentIndex = i;
                break;
            }
        }
    }
}

// write the new place in the summary
void addMove(Player *player, char summary[])
{
    char number[20];

    addText(summary, player->Pokemons[player->currentIndex].name);
    addText(summary, " moved to (");
    numberToText(player->position.x, number);
    addText(summary, number);
    addText(summary, ",");
    numberToText(player->position.y, number);
    addText(summary, number);
    addText(summary, "). ");
}

void Round(Player *player1, Player *player2, RoundLog *log, int number)
{
    int choice1, choice2;
    int move1 = 0;
    int move2 = 0;
    Position cell1, cell2;

    log->roundNumber = number;
    log->summary[0] = '\0';

    printf("\n--- Round %d ---\n", number);
    printBoard(player1, player2);

    do
    {
        printf("Player 1 choose:\n1 - Attack\n2 - Change Pokemon\n3 - Move\n");
        scanf("%d", &choice1);
    } while (choice1 < 1 || choice1 > 3);

    do
    {
        printf("Player 2 choose:\n1 - Attack\n2 - Change Pokemon\n3 - Move\n");
        scanf("%d", &choice2);
    } while (choice2 < 1 || choice2 > 3);

    if (choice1 == 1)
        move1 = chooseMove(player1);
    if (choice1 == 2)
    {
        player1->currentIndex = choosePokemon(player1);
        addText(log->summary, "Player 1 changed to ");
        addText(log->summary, player1->Pokemons[player1->currentIndex].name);
        addText(log->summary, ". ");
    }
    if (choice1 == 3)
        cell1 = chooseCell(player1, player2);

    if (choice2 == 1)
        move2 = chooseMove(player2);
    if (choice2 == 2)
    {
        player2->currentIndex = choosePokemon(player2);
        addText(log->summary, "Player 2 changed to ");
        addText(log->summary, player2->Pokemons[player2->currentIndex].name);
        addText(log->summary, ". ");
    }
    if (choice2 == 3)
        cell2 = chooseCell(player2, player1);

    // faster one moves first
    if (player1->Pokemons[player1->currentIndex].speed >= player2->Pokemons[player2->currentIndex].speed)
    {
        if (choice1 == 3)
        {
            player1->position = cell1;
            addMove(player1, log->summary);
        }
        if (choice2 == 3)
        {
            if (cell2.x == player1->position.x && cell2.y == player1->position.y)
            {
                printf("Player 2 can't move there\n");
                addText(log->summary, "Player 2 could not move. ");
            }
            else
            {
                player2->position = cell2;
                addMove(player2, log->summary);
            }
        }
    }
    else
    {
        if (choice2 == 3)
        {
            player2->position = cell2;
            addMove(player2, log->summary);
        }
        if (choice1 == 3)
        {
            if (cell1.x == player2->position.x && cell1.y == player2->position.y)
            {
                printf("Player 1 can't move there\n");
                addText(log->summary, "Player 1 could not move. ");
            }
            else
            {
                player1->position = cell1;
                addMove(player1, log->summary);
            }
        }
    }

    applyDamage(player1, player2, move1, move2, log->summary);

    nextPokemon(player1, log->summary);
    nextPokemon(player2, log->summary);
}

// 1 if the player still has a pokemon alive
int hasAlive(Player *player)
{
    int i;

    for (i = 0; i < 6; i++)
    {
        if (player->Pokemons[i].currentHP > 0)
            return 1;
    }
    return 0;
}

void game(Player *player1, Player *player2)
{
    RoundLog *history = NULL;
    RoundLog *temp;
    int count = 0;
    int i;

    while (hasAlive(player1) == 1 && hasAlive(player2) == 1)
    {
        // make the history one bigger for this round
        // temp so i don't lose history if realloc fails
        temp = (RoundLog*)realloc(history, (count + 1) * sizeof(RoundLog));
        if (temp == NULL)
        {
            printf("Not enough memory for the history\n");
            free(history);
            history = NULL;
            return;
        }
        history = temp;
        count++;

        Round(player1, player2, &history[count - 1], count);
    }

    if (hasAlive(player1) == 1)
        printf("\n%s wins!\n", player1->name);
    else
        printf("\n%s wins!\n", player2->name);

    printf("\nBattle history:\n");
    for (i = 0; i < count; i++)
        printf("Round %d: %s\n", history[i].roundNumber, history[i].summary);

    free(history);
    history = NULL;
}
