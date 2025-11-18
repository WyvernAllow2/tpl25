#ifndef LEXER_H
#define LEXER_H

#include <stddef.h>
#include <stdint.h>

#include "token.h"

typedef struct Lexer {
    const char *source;
    size_t source_len;

    size_t start;
    size_t current;

    size_t line;
    size_t line_start;
} Lexer;

void lexer_init(Lexer *lexer, const char *source, size_t source_len);
Token lexer_next(Lexer *lexer);

#endif /* LEXER_H */
