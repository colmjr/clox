#ifndef clox_chunk_h
#define clox_chunk_h

#include "common.h"
#include "value.h"

typedef enum {
    OP_CONSTANT,
    OP_NEGATE,
    OP_ADD,
    OP_SUBTRACT,
    OP_MULTIPLY,
    OP_DIVIDE,
    OP_RETURN,
} OpCode;

typedef struct {
    int line;
    int length;
} LineEntry;
// Running line count
typedef struct {
    int count;
    int capacity;
    LineEntry *lines;
} LineRun;

typedef struct {
    int count;
    int capacity;
    uint8_t *code;
    LineRun linerun;
    ValueArray constants;
} Chunk;

void initChunk(Chunk *chunk);
void writeChunk(Chunk *chunk, uint8_t byte, int line);
int addConstant(Chunk *chunk, Value value);
void freeChunk(Chunk *chunk);

void initLineRun(LineRun *linerun);
void writeLineRun(LineRun *linerun, int line);
void freeLineRun(LineRun *linerun);
int getLine(const LineRun *linerun, int offset);

#endif
