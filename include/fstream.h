#ifndef FSTREAM_H
#define FSTREAM_H


#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>


// input file stream
typedef struct IFStream {
    FILE* f; // file
    const char* path;
    uint8_t* buf; // buffer
    size_t
        pos, // current position in buffer
        size, // buffer size
        loaded; // bytes loaded in buffer
} IFStream;

typedef enum FStreamStatus {
    FSTREAM_FINE = 0,
    
    // input stream
    IFSTREAM_NEXT_EOF,
    IFSTREAM_NEXT_ERR
} FStreamStatus;


IFStream* ifstream_new(const char*, size_t);
void ifstream_delete(IFStream*);

FStreamStatus ifstream_next(IFStream*);

int ifstream_getb(IFStream*, uint8_t*);


#endif