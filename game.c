#include "game.h"
#include "bitops.h"
#include <stdio.h>
#include <stdlib.h>

static int valid_dark_square(int pos){
    if(pos < 0 || pos >= 64) return 0;
    int r = pos/8, c = pos%8;
    return ((r + c) & 1);
}

void InitStandard(GameState *g){
    g->red = 0;
    g->black = 0;
    g->kings = 0;
    g->turn = 0;

    for(int r=0; r<3; ++r){
        for(int c=0; c<8; ++c){
            int pos = r*8 + c;
            if(valid_dark_square(pos)) g->red = SetBit64(g->red,pos);
        }
    }
    for(int r=5; r<8; ++r){
        for(int c=0; c<8; ++c){
            int pos = r*8 + c;
            if(valid_dark_square(pos)) g->black = SetBit64(g->black,pos);
        }
    }
}

void PrintBoard(const GameState *g){
    printf("    a b c d e f g h\n");
    for(int r=7; r>=0; --r){
        printf(" %d  ", r+1);
        for(int c=0; c<8; ++c){
            int pos = r*8 + c;
            if(!valid_dark_square(pos)){
                printf(". ");
                continue;
            }
            int isRed = GetBit64(g->red,pos);
            int isBlack = GetBit64(g->black,pos);
            int isKing = GetBit64(g->kings,pos);
            if(isRed){
                printf(isKing ? "R " : "r ");
            } else if(isBlack){
                printf(isKing ? "B " : "b ");
            } else {
                printf("_ ");
            }
        }
        printf(" %d\n", r+1);
    }
    printf("    a b c d e f g h\n");
    printf("Turn: %s\n", g->turn==0 ? "Red" : "Black");
}

int IsOccupied(const GameState *g, int pos){
    return GetBit64(g->red,pos) || GetBit64(g->black,pos);
}

int IsKing(const GameState *g, int pos){
    return GetBit64(g->kings,pos);
}
// Helper to count bits for available moves
static int in_bounds(int r, int c){ return r>=0 && r<8 && c>=0 && c<8; }
static int color_at(const GameState *g, int pos){
    if(GetBit64(g->red,pos)) return 0;
    if(GetBit64(g->black,pos)) return 1;
    return -1;
}

int HasAnyMoves(const GameState *g, int player){
    uint64_t me = player==0 ? g->red : g->black;
    for(int pos=0; pos<64; ++pos){
        if(!GetBit64(me,pos)) continue;
        int r = pos/8, c = pos%8;
        int dirs[4][2] = {{1,1},{1,-1},{-1,1},{-1,-1}};
        int isKing = GetBit64(g->kings,pos);
        for(int d=0; d<4; ++d){
            int nr = r + dirs[d][0];
            int nc = c + dirs[d][1];
            if(!in_bounds(nr,nc)) continue;
            int to = nr*8 + nc;
            if(valid_dark_square(to) && !IsOccupied(g,to)){
                if(!isKing){
                    if(player==0 && dirs[d][0]<0) continue;
                    if(player==1 && dirs[d][0]>0) continue;
                }
                return 1;
            }
        }
    }
    return 0;
}

int HasAnyCaptures(const GameState *g, int player){
    uint64_t me = player==0 ? g->red : g->black;
    for(int pos=0; pos<64; ++pos){
        if(!GetBit64(me,pos)) continue;
        int r = pos/8, c = pos%8;
        int dirs[4][2] = {{1,1},{1,-1},{-1,1},{-1,-1}};
        int isKing = GetBit64(g->kings,pos);
        for(int d=0; d<4; ++d){
            int mr = r + dirs[d][0];
            int mc = c + dirs[d][1];
            int jr = r + 2*dirs[d][0];
            int jc = c + 2*dirs[d][1];
            if(!in_bounds(mr,mc) || !in_bounds(jr,jc)) continue;
            int mid = mr*8 + mc;
            int land = jr*8 + jc;
            if(!valid_dark_square(mid) || !valid_dark_square(land)) continue;
            if(IsOccupied(g,land)) continue;
            int midc = color_at(g,mid);
            if(midc != -1 && midc != player){
                if(!isKing){
                    if(player==0 && dirs[d][0]<0) continue;
                    if(player==1 && dirs[d][0]>0) continue;
                }
                return 1;
            }
        }
    }
    return 0;
}

int MakeMoveSequence(GameState *g, int *seq, int len){
    if(len < 2) return 0;
    int player = g->turn;
    int mustCapture = HasAnyCaptures(g, player);
    int moved = 0;
    for(int i=1; i<len; i++){
        int from = seq[i-1], to = seq[i];
        if(!valid_dark_square(from) || !valid_dark_square(to)) return 0;
        int dr = (to/8) - (from/8);
        int dc = (to%8) - (from%8);
        int absdr = abs(dr), absdc = abs(dc);
        int isKing = GetBit64(g->kings, from);

        if(absdr==1 && absdc==1 && !mustCapture){
            // simple move
            if(!isKing){
                if(player==0 && dr<0) return 0;
                if(player==1 && dr>0) return 0;
            }
            if(IsOccupied(g,to)) return 0;
            if(player==0){
                g->red = ClearBit64(g->red, from);
                g->red = SetBit64(g->red, to);
            } else {
                g->black = ClearBit64(g->black, from);
                g->black = SetBit64(g->black, to);
            }
            if(GetBit64(g->kings,from)){
                g->kings = ClearBit64(g->kings,from);
                g->kings = SetBit64(g->kings,to);
            }
            moved = 1;
        }
        else if(absdr==2 && absdc==2){
            // capture
            int mr = (from/8) + dr/2;
            int mc = (from%8) + dc/2;
            int mid = mr*8 + mc;
            int midc = color_at(g,mid);
            if(midc==-1 || midc==player) return 0;
            if(IsOccupied(g,to)) return 0;

            if(player==0){
                g->red = ClearBit64(g->red, from);
                g->red = SetBit64(g->red, to);
                g->black = ClearBit64(g->black, mid);
            } else {
                g->black = ClearBit64(g->black, from);
                g->black = SetBit64(g->black, to);
                g->red = ClearBit64(g->red, mid);
            }

            if(GetBit64(g->kings,from)){
                g->kings = ClearBit64(g->kings,from);
                g->kings = SetBit64(g->kings,to);
            }
            moved = 1;
        } else {
            return 0;
        }
    }

    if(!moved) return 0;
    g->turn = 1 - g->turn;
    return 1;
}

int IsWin(const GameState *g, int *winner){
    if(CountBits64(g->red)==0){ *winner = 1; return 1; }
    if(CountBits64(g->black)==0){ *winner = 0; return 1; }
    if(!HasAnyMoves(g,0)){ *winner = 1; return 1; }
    if(!HasAnyMoves(g,1)){ *winner = 0; return 1; }
    return 0;
}

int SaveGame(const GameState *g, const char *path){
    FILE *f = fopen(path,"w");
    if(!f) return 0;
    fprintf(f,"%016llx %016llx %016llx %d\n",
        (unsigned long long)g->red,
        (unsigned long long)g->black,
        (unsigned long long)g->kings,
        g->turn);
    fclose(f);
    return 1;
}

int LoadGame(GameState *g, const char *path){
    FILE *f = fopen(path,"r");
    if(!f) return 0;
    unsigned long long r,b,k;
    int t;
    if(fscanf(f,"%llx %llx %llx %d",&r,&b,&k,&t)!=4){ fclose(f); return 0; }
    g->red = (uint64_t)r;
    g->black = (uint64_t)b;
    g->kings = (uint64_t)k;
    g->turn = t;
    fclose(f);
    return 1;
}
