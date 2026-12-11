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

        // look for the type
        getWord(line, &pos, word);
        for (t = 0; t < 18; t++)
        {
            if (strcmp(types[t].name, word) == 0)
            {
                break;
            }
        }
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
