#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pokemon.h"

int initializeTypes(Type types[])
{
    FILE *file;
    char line[100];
    char number[30];
    int t, e, pos;

    file = fopen("types.txt", "r");
    if (file == NULL)
    {
        printf("Error: could not open types.txt\n");
        return 0;
    }

    for (t = 0; t < 18; t++)
    {
        // type name
        fgets(line, sizeof(line), file);
        removeNewline(line);
        strcpy(types[t].name, line);

        // the 18 lines under it
        for (e = 0; e < 18; e++)
        {
            fgets(line, sizeof(line), file);
            removeNewline(line);

            pos = 0;
            strcpy(types[t].effects[e].atkName, types[t].name);
            getWord(line, &pos, types[t].effects[e].defName);
            getWord(line, &pos, number);
            types[t].effects[e].multiplier = textToDouble(number);
        }

        strcpy(types[t].effects[18].atkName, types[t].name);
        strcpy(types[t].effects[18].defName, "None");
        types[t].effects[18].multiplier = 1;
    }

    fclose(file);

    // add None at the end, all 1
    strcpy(types[18].name, "None");
    for (e = 0; e < 19; e++)
    {
        strcpy(types[18].effects[e].atkName, "None");
        strcpy(types[18].effects[e].defName, types[e].name);
        types[18].effects[e].multiplier = 1;
    }

    return 1;
}

int initializeMoves(Move **moves, int *moveCount, Type types[])
{
    FILE *file;
    Move *list;
    char line[100];
    char word[30];
    int count = 0;
    int i, pos, t;

    file = fopen("moves.txt", "r");
    if (file == NULL)
    {
        printf("Error: could not open moves.txt\n");
        return 0;
    }

    // count lines first so i know the size for malloc
    while (fgets(line, sizeof(line), file) != NULL)
    {
        count++;
    }
    fclose(file);

    list = (Move*)malloc(count * sizeof(Move));
    if (list == NULL)
    {
        printf("Error: not enough memory for moves\n");
        return 0;
    }

    // open again to go back to the start
    file = fopen("moves.txt", "r");
    if (file == NULL)
    {
        printf("Error: could not open moves.txt\n");
        free(list);
        list = NULL;
        return 0;
    }

    for (i = 0; i < count; i++)
    {
        fgets(line, sizeof(line), file);
        removeNewline(line);
        pos = 0;

        getWord(line, &pos, list[i].name);

        getWord(line, &pos, word);
        t = findType(types, word);
        list[i].type = types[t];

        getWord(line, &pos, word);
        if (strcmp(word, "Physical") == 0)
        {
            list[i].category = PHYSICAL;
            list[i].range = 2;
        }
        else
        {
            list[i].category = SPECIAL;
            list[i].range = 4;
        }

        getWord(line, &pos, word);
        list[i].power = textToDouble(word);
    }

    fclose(file);

    *moves = list;
    *moveCount = count;
    return 1;
}

int initializePokemons(Pokemon **pokemons, int *pokemonCount, Type types[], Move moves[], int moveCount)
{
    FILE *file;
    Pokemon *list;
    char line[100];
    char word[30];
    int count = 0;
    int chosen[4];
    int i, j, k, pos, t, r, found;

    file = fopen("pokemon.txt", "r");
    if (file == NULL)
    {
        printf("Error: could not open pokemon.txt\n");
        return 0;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        count++;
    }
    fclose(file);

    list = (Pokemon*)malloc(count * sizeof(Pokemon));
    if (list == NULL)
    {
        printf("Error: not enough memory for pokemons\n");
        return 0;
    }

    file = fopen("pokemon.txt", "r");
    if (file == NULL)
    {
        printf("Error: could not open pokemon.txt\n");
        free(list);
        list = NULL;
        return 0;
    }

    for (i = 0; i < count; i++)
    {
        fgets(line, sizeof(line), file);
        removeNewline(line);
        pos = 0;

        getWord(line, &pos, list[i].name);

        // first type
        getWord(line, &pos, word);
        t = findType(types, word);
        list[i].types[0] = types[t];

        // second type, "-" means None
        getWord(line, &pos, word);
        if (strcmp(word, "-") == 0)
        {
            t = 18;
        }
        else
        {
            t = findType(types, word);
        }
        list[i].types[1] = types[t];

        getWord(line, &pos, word);
        list[i].maxHP = textToDouble(word);
        list[i].currentHP = list[i].maxHP;

        getWord(line, &pos, word);
        list[i].attack = (int)textToDouble(word);
        getWord(line, &pos, word);
        list[i].defense = (int)textToDouble(word);
        getWord(line, &pos, word);
        list[i].spAtk = (int)textToDouble(word);
        getWord(line, &pos, word);
        list[i].spDef = (int)textToDouble(word);
        getWord(line, &pos, word);
        list[i].speed = (int)textToDouble(word);

        // pick 4 random moves, no repeats
        j = 0;
        while (j < 4)
        {
            r = rand() % moveCount;

            found = 0;
            for (k = 0; k < j; k++){
                if (chosen[k] == r)
                {
                    found = 1;
                }
            }

            if (found == 0){
                chosen[j] = r;
                list[i].moves[j] = moves[r];
                j++;
            }
        }
    }

    fclose(file);

    *pokemons = list;
    *pokemonCount = count;
    return 1;
}

void initializePlayer(Player *player, char name[],
     Pokemon pokemons[], int pokemonCount, int x, int y)
{
    int chosen[6];
    int j, k, r, found;

    strcpy(player->name, name);

    // pick 6 random pokemons, no repeats
    j = 0;
    while (j < 6){
        r = rand() % pokemonCount;

        found = 0;
        for (k = 0; k < j; k++){
            if (chosen[k] == r){
                found = 1;
            }
        }

        if (found == 0){
            chosen[j] = r;
            player->Pokemons[j] = pokemons[r];
            j++;
        }
    }

    player->currentIndex = 1;
    player->position.x = x;
    player->position.y = y;
}

int initialize(Type types[], Move **moves, int *moveCount,
     Pokemon **pokemons, int *pokemonCount, Player *player1, Player *player2)
{
    if(initializeTypes(types)== 0){
        return 0;
    }
    if(initializeMoves(moves, moveCount, types)== 0){
        return 0;
    }
    if(initializePokemons(pokemons, pokemonCount, types, *moves, *moveCount)== 0){
        return 0;
    }

    initializePlayer(player1, "Player 1", *pokemons, *pokemonCount, 0, 4);
    initializePlayer(player2, "Player 2", *pokemons, *pokemonCount, 9, 4);

    return 1;
}

void freeMemory(Move **moves, Pokemon **pokemons)
{
    free(*moves);
    *moves = NULL;

    free(*pokemons);
    *pokemons = NULL;
}
