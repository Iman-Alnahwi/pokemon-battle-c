#include <stdlib.h>
#include "pokemon.h"

int main(void)
{
    Type Types[19];
    Move *Moves = NULL;
    int moveCount = 0;
    Pokemon *Pokemons = NULL;
    int pokemonCount = 0;

    initializeTypes(Types);
    initializeMoves(&Moves, &moveCount, Types);
    initializePokemons(&Pokemons, &pokemonCount, Types, Moves, moveCount);

    return 0;
}
