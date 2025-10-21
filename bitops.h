#ifndef BITOPS_H
#define BITOPS_H

#include <stdint.h>

uint64_t SetBit64(uint64_t value, int pos);
uint64_t ClearBit64(uint64_t value, int pos);
uint64_t ToggleBit64(uint64_t value, int pos);
int GetBit64(uint64_t value, int pos);
int CountBits64(uint64_t value);
uint64_t ShiftLeft64(uint64_t value, int positions);
uint64_t ShiftRight64(uint64_t value, int positions);
void PrintBinary64(uint64_t value);
void PrintHex64(uint64_t value);

#endif // BITOPS_H
