#ifndef GAME_H
#define GAME_H

#include <stdint.h>

typedef struct {
    uint64_t red;    // red pieces (player 0)
    uint64_t black;  // black pieces (player 1)
    uint64_t kings;  // kings for both players
    int turn;        // 0 = red, 1 = black
} GameState;

void InitStandard(GameState *g);
void PrintBoard(const GameState *g);
int IsOccupied(const GameState *g, int pos);
int IsKing(const GameState *g, int pos);
int MakeMoveSequence(GameState *g, int *seq, int len);
int HasAnyCaptures(const GameState *g, int player);
int HasAnyMoves(const GameState *g, int player);
int IsWin(const GameState *g, int *winner);
int SaveGame(const GameState *g, const char *path);
int LoadGame(GameState *g, const char *path);

#endif // GAME_H
