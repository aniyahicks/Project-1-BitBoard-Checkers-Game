#include "bitops.h"
#include <stdio.h>

uint64_t SetBit64(uint64_t value, int pos){
    if(pos < 0 || pos >= 64) return value;
    return value | (1ULL << pos);
}

uint64_t ClearBit64(uint64_t value, int pos){
    if(pos < 0 || pos >= 64) return value;
    return value & ~(1ULL << pos);
}

uint64_t ToggleBit64(uint64_t value, int pos){
    if(pos < 0 || pos >= 64) return value;
    return value ^ (1ULL << pos);
}

int GetBit64(uint64_t value, int pos){
    if(pos < 0 || pos >= 64) return 0;
    return (int)((value >> pos) & 1ULL);
}

int CountBits64(uint64_t value){
    return __builtin_popcountll(value);
}

uint64_t ShiftLeft64(uint64_t value, int positions){
    if(positions < 0) return ShiftRight64(value, -positions);
    if(positions >= 64) return 0;
    return value << positions;
}

uint64_t ShiftRight64(uint64_t value, int positions){
    if(positions < 0) return ShiftLeft64(value, -positions);
    if(positions >= 64) return 0;
    return value >> positions;
}

void PrintBinary64(uint64_t value){
    for(int r=7; r>=0; --r){
        for(int c=7; c>=0; --c){
            int pos = r*8 + c;
            putchar(GetBit64(value,pos) ? '1' : '0');
        }
        putchar('\n');
    }
}

void PrintHex64(uint64_t value){
    printf("0x%016llx\n", (unsigned long long)value);
}
