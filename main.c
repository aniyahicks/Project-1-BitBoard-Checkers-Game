#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "game.h"

int coord_to_pos(const char *s){
    if(strlen(s)<2) return -1;
    char file = s[0];
    char rank = s[1];
    if(file<'a' || file>'h' || rank<'1' || rank>'8') return -1;
    int c = file - 'a';
    int r = rank - '1';
    return r*8 + c;
}

void print_help(){
    printf("Commands:\n");
    printf("  move <from>-<to>[-<to>...] : Move or capture sequence\n");
    printf("  save <file>                 : Save game state\n");
    printf("  load <file>                 : Load game state\n");
    printf("  show                        : Display board\n");
    printf("  help                        : Show this help\n");
    printf("  quit                        : Exit game\n");
}

int main(){
    GameState g;
    InitStandard(&g);
    PrintBoard(&g);
    print_help();

    char input[256];
    while(1){
        printf("> ");
        if(!fgets(input,sizeof(input),stdin)) break;
        input[strcspn(input,"\n")] = 0;
        char *cmd = strtok(input," ");

        if(!cmd) continue;
        if(strcmp(cmd,"quit")==0) break;
        else if(strcmp(cmd,"help")==0) print_help();
        else if(strcmp(cmd,"show")==0) PrintBoard(&g);
        else if(strcmp(cmd,"save")==0){
            char *fname = strtok(NULL," ");
            if(fname && SaveGame(&g,fname))
                printf("Game saved to %s\n", fname);
            else printf("Save failed\n");
        }
        else if(strcmp(cmd,"load")==0){
            char *fname = strtok(NULL," ");
            if(fname && LoadGame(&g,fname)){
                printf("Game loaded from %s\n", fname);
                PrintBoard(&g);
            } else printf("Load failed\n");
        }
        else if(strcmp(cmd,"move")==0){
            char *path = strtok(NULL,"");
            if(!path){ printf("Usage: move a3-b4 or a3-c5-e7\n"); continue; }

            int seq[32], len=0;
            char *tok = strtok(path,"-");
            while(tok && len<32){
                seq[len++] = coord_to_pos(tok);
                tok = strtok(NULL,"-");
            }
            if(len<2){ printf("Need at least 2 positions.\n"); continue; }

            if(MakeMoveSequence(&g,seq,len)){
                PrintBoard(&g);
                int winner;
                if(IsWin(&g,&winner)){
                    printf("Game over! Winner: %s\n", winner==0?"Red":"Black");
                    break;
                }
            } else {
                printf("Invalid move.\n");
            }
        } else {
            printf("Unknown command. Type help.\n");
        }
    }

    printf("Exiting game.\n");
    return 0;
}
