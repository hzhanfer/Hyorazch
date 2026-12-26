#ifndef LX_H
#define LX_H


#include <stdlib.h>

#include "lang.h"
#include "fstream.h"


typedef struct Lexer Lexer;
typedef struct Lang Lang;


typedef enum TokenType {
    TT_NONE = -1,
    TT_EOF,
    TT_ID
} TokenType;

typedef enum TokenVal {
    char* str;
} TokenVal;

typedef struct Token {
    TokenType tt;
    size_t ln, col;
    TokenVal val;
} Token;


struct Lexer {
    // owner
    Lang* lang;
    
    // input
    IFStream* ifs;
    
    // tokens
    Token t; // token buf
    Token* tks; // tokens
    
    // state
    size_t ln, col;
};


Lexer* lexer_new(Lang*);
void lexer_delete(Lexer*);

int lexer_run(Lexer*);


#endif
