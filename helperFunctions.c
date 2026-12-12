#include <string.h>
#include "pokemon.h"

void removeNewline(char text[])
{
    int i = 0;

    while (text[i] != '\0')
    {
        if (text[i] == '\n')
        {
            text[i] = '\0';
            break;
        }
        i++;
    }
}

// gets one word, pos remembers where i stopped
void getWord(char line[], int *pos, char word[])
{
    int i = 0;

    while (line[*pos] == ' ')
    {
        (*pos)++;
    }

    while (line[*pos] != ' ' && line[*pos] != '\0')
    {
        word[i] = line[*pos];
        i++;
        (*pos)++;
    }
    word[i] = '\0';
}

// "0.5" -> 0.5
double textToDouble(char text[])
{
    double result = 0;
    double place = 0.1;
    int i = 0;

    while (text[i] >= '0' && text[i] <= '9')
    {
        result = result * 10 + (text[i] - '0');
        i++;
    }

    if (text[i] == '.')
    {
        i++;
        while (text[i] >= '0' && text[i] <= '9')
        {
            result = result + (text[i] - '0') * place;
            place = place / 10;
            i++;
        }
    }

    return result;
}

// returns where the type is in the array
int findType(Type types[], char name[])
{
    int t;

    for (t = 0; t < 18; t++)
    {
        if (strcmp(types[t].name, name) == 0)
        {
            break;
        }
    }

    return t;
}
