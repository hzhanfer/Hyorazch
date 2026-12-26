#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "fstream.h"
#include "project.h"


IFStream* ifstream_new(const char* path, size_t size) {
    FILE* f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, PROJECT ": could not open file '%s'\n", path);
        return NULL;
    }
    
    IFStream* ifs = calloc(1, sizeof(IFStream));
    if (!ifs) {
        fprintf(stderr, PROJECT ": not enough memory to create input stream for file '%s'\n", path);
        fclose(f);
        return NULL;
    }
    
    uint8_t* buf = malloc(size);
    if (!buf) {
        fprintf(stderr, PROJECT ": not enough memory to create buffer for input stream of file '%s'\n", path);
        fclose(f);
        free(ifs);
        return NULL;
    }
    
    ifs->f = f;
    ifs->buf = buf;
    ifs->size = size;
    ifs->path = path;
    return ifs;
}

void ifstream_delete(IFStream* ifs) {
    fclose(ifs->f);
    free(ifs->buf);
    free(ifs);
}


FStreamStatus ifstream_next(IFStream* ifs) {
    size_t n = fread(ifs->buf, 1, ifs->size, ifs->f);

    if (ferror(ifs->f)) {
        fprintf(stderr, PROJECT ": unknown error during reading of file '%s'\n", ifs->path);
        return IFSTREAM_NEXT_ERR;
    }

    ifs->pos = 0; // back to buffer start
    ifs->loaded = n;

    if (n == 0 && feof(ifs->f)) // end of file
        return IFSTREAM_NEXT_EOF;

    return FSTREAM_FINE;
}


int ifstream_getb(IFStream* ifs, uint8_t* out) {
    if (ifs->pos >= ifs->loaded)
        return 0;

    *out = ifs->buf[ifs->pos++];
    return 1;
}
