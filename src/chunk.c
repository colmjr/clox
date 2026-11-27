#include "chunk.h"
#include "memory.h"
#include "value.h"
#include <stdlib.h>

void initChunk(Chunk *chunk) {
    chunk->count = 0;
    chunk->capacity = 0;
    chunk->code = NULL;
    initLineRun(&chunk->linerun);
    initValueArray(&chunk->constants);
}

void writeChunk(Chunk *chunk, uint8_t byte, int line) {
    if (chunk->capacity < chunk->count + 1) {
        int oldCapacity = chunk->capacity;
        chunk->capacity = GROW_CAPACITY(oldCapacity);
        chunk->code =
            GROW_ARRAY(uint8_t, chunk->code, oldCapacity, chunk->capacity);
    }

    chunk->code[chunk->count] = byte;
    writeLineRun(&chunk->linerun, line);
    chunk->count++;
}

void freeChunk(Chunk *chunk) {
    FREE_ARRAY(uint8_t, chunk->code, chunk->capacity);
    freeLineRun(&chunk->linerun);
    freeValueArray(&chunk->constants);
    initChunk(chunk);
}

// returns index where const was appended
int addConstant(Chunk *chunk, Value value) {
    writeValueArray(&chunk->constants, value);
    return chunk->constants.count - 1;
}

void initLineRun(LineRun *linerun) {
    linerun->count = 0;
    linerun->capacity = 0;
    linerun->lines = NULL;
}

void writeLineRun(LineRun *linerun, int line) {
    if (linerun->count > 0 && linerun->lines[linerun->count - 1].line == line) {
        linerun->lines[linerun->count - 1].length++;
        return;
    }
    if (linerun->capacity < linerun->count + 1) {
        int oldCapacity = linerun->capacity;
        linerun->capacity = GROW_CAPACITY(oldCapacity);
        linerun->lines = GROW_ARRAY(LineEntry, linerun->lines, oldCapacity,
                                    linerun->capacity);
    }
    /* if linerun->lines[linerun->count]  */
    linerun->lines[linerun->count] = (LineEntry){
        .line = line,
        .length = 1,
    };
    linerun->count++;
}

void freeLineRun(LineRun *linerun) {
    FREE_ARRAY(LineRun, linerun->lines, linerun->capacity);
    initLineRun(linerun);
}

int getLine(const LineRun *linerun, int offset) {
    if (offset < 0) {
        return -1;
    }
    for (int i = 0; i < linerun->count; i++) {
        LineEntry run = linerun->lines[i];
        if (offset < run.length) {
            return run.line;
        }
        offset -= run.length;
    }
    return -1;
}
