#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "lx.h"
#include "lang.h"
#include "fstream.h"
#include "project.h"


Lexer* lexer_new(Lang* lang) {
    Lexer* lx = calloc(1, sizeof(Lexer));
    if (!lx) {
        fprintf(stderr, PROJECT ": not enough memory to create lexer for file '%s'\n", lang->f_path);
        return NULL;
    }
    
    lx->lang = lang;
    lx->ifs = lang->ifs;
    lx->t.tt = TT_EOF;
    lx->t.ln = 1;
    lx->t.col = 1;
    lx->ln = 1;
    lx->col = 1;
    return lx;
}

void lexer_delete(Lexer* lx) {
    free(lx);
}


static inline int step(Lexer* lx) {
    char c;
    
    if (!ifstream_getb(lx->ifs, (uint8_t*)&c)) {
        if (ifstream_next(lx->ifs) == IFSTREAM_NEXT_ERR)
            return 0;
        
        ifstream_getb(lx->ifs, (uint8_t*)&c);
    }
    
    switch(c) {
        
    }
}

int lexer_run(Lexer* lx) {
    while (step(lx));
    
    return 1;
}
