#include "lang.h"


int main(void) {
    Lang* lang = lang_new("./tests/1.txt");
    if (!lang) return 1;
    
    lang_run(lang);
    
    lang_delete(lang);
    return 0;
}