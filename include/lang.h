#ifndef LANG_H
#define LANG_H


#include "fstream.h"
#include "lx.h"


#define LANG_IFSBUF_SIZE 4096 // input stream buffer size


typedef struct Lexer Lexer;


typedef struct Lang {
    // input file
    const char* f_path;
    IFStream* ifs;
    
    // general
    Lexer* lx;
} Lang;


Lang* lang_new(const char*);
void lang_delete(Lang*);

int lang_run(Lang*);


#endif