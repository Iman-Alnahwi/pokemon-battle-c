#include <stdlib.h>
#include "pokemon.h"

int main(void)
{
    Type Types[19];
    Move *Moves = NULL;
    int moveCount = 0;

    initializeTypes(Types);
    initializeMoves(&Moves, &moveCount, Types);

    return 0;
}
