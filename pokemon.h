#ifndef POKEMON_H
#define POKEMON_H

typedef struct {
    char atkName[30];
    char defName[30];
    double multiplier;
} TypeEffect;

typedef struct {
    char name[30];
    TypeEffect effects[19]; // 18 types + None
} Type;

typedef enum {
    PHYSICAL,
    SPECIAL
} Category;

typedef struct {
    char name[30];
    Type type;
    Category category;
    double power;
    int range;
} Move;

typedef struct {
    int x; // column
    int y; // row
} Position;

typedef struct {
    char name[30];
    Type types[2];
    double maxHP;
    double currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;
    Move moves[4];
} Pokemon;

typedef struct {
    char name[30];
    Pokemon Pokemons[6];
    int currentIndex;
    Position position;
} Player;

typedef struct {
    int roundNumber;
    char summary[200];
} RoundLog;

// helperFunctions.c
void removeNewline(char text[]);
void getWord(char line[], int *pos, char word[]);
double textToDouble(char text[]);
int findType(Type types[], char name[]);
void addText(char summary[], char text[]);
void numberToText(int number, char text[]);

// initialize.c
int initializeTypes(Type types[]);
int initializeMoves(Move **moves, int *moveCount, Type types[]);
int initializePokemons(Pokemon **pokemons, int *pokemonCount, Type types[], Move moves[], int moveCount);
void initializePlayer(Player *player, char name[], Pokemon pokemons[], int pokemonCount, int x, int y);
int initialize(Type types[], Move **moves, int *moveCount, Pokemon **pokemons, int *pokemonCount, Player *player1, Player *player2);
void freeMemory(Move **moves, Pokemon **pokemons);

// game.c
int calculateDistance(Position p1, Position p2);
void printBoard(Player *player1, Player *player2);
void doAttack(Player *attacker, Player *defender, int m, char summary[]);
void applyDamage(Player *player1, Player *player2, int move1, int move2, char summary[]);
int chooseMove(Player *player);
int choosePokemon(Player *player);
Position chooseCell(Player *player, Player *other);
void nextPokemon(Player *player, char summary[]);
void addMove(Player *player, char summary[]);
void Round(Player *player1, Player *player2, RoundLog *log, int number);
int hasAlive(Player *player);
void game(Player *player1, Player *player2);

#endif
