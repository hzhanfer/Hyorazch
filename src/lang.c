#include <stdlib.h>

#include "lang.h"
#include "lx.h"
#include "fstream.h"
#include "project.h"


Lang* lang_new(const char* f_path) {
    IFStream* ifs = ifstream_new(f_path, LANG_IFSBUF_SIZE);
    if (!ifs) return NULL;
    
    Lang* lang = calloc(1, sizeof(Lang));
    if (!lang) {
        fprintf(stderr, PROJECT ": not enough memory to create language state for file '%s'.\n", f_path);
        ifstream_delete(ifs);
        return NULL;
    }
    
    lang->f_path = f_path;
    
    Lexer* lx = lexer_new(lang);
    if (!lx) {
        ifstream_delete(ifs);
        free(lang);
        return NULL;
    }
    
    lang->ifs = ifs;
    lang->lx = lx;
    return lang;
}

void lang_delete(Lang* lang) {
    ifstream_delete(lang->ifs);
    lexer_delete(lang->lx);
    free(lang);
}


int lang_run(Lang* lang) {
    if (!lexer_run(lang->lx))
        return 0;
    
    return 1;
}
