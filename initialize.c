#include <stdio.h>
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
        // first line of each group is the attacking type
        if (fgets(line, sizeof(line), file) == NULL)
        {
            printf("Error: types.txt is not complete\n");
            fclose(file);
            return 0;
        }
        removeNewline(line);
        strcpy(types[t].name, line);

        // next 18 lines: defending type and multiplier
        for (e = 0; e < 18; e++)
        {
            if (fgets(line, sizeof(line), file) == NULL)
            {
                printf("Error: types.txt is not complete\n");
                fclose(file);
                return 0;
            }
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

    // None type, multiplier is 1 for everything
    strcpy(types[18].name, "None");
    for (e = 0; e < 19; e++)
    {
        strcpy(types[18].effects[e].atkName, "None");
        strcpy(types[18].effects[e].defName, types[e].name);
        types[18].effects[e].multiplier = 1;
    }

    return 1;
}
