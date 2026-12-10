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

// copies the next word from line into word, starting at *pos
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

// turns text like "0.5" or "40.0" into a number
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
