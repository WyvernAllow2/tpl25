#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "lexer.h"

#define REPL_BUFFER_LEN 256

static void print_token(Token token) {
    printf("[ln: %zu, col: %zu] %s ", token.line, token.column, token_type_to_str(token.type));

    switch (token.type) {
    case TOK_ERROR:
        printf("-> %s\n", token.as.error.message);
        break;
    case TOK_NUMBER:
        printf("-> %d\n", token.as.number.value);
        break;
    case TOK_IDENTIFIER:
        printf("-> %.*s\n", (int)token.as.identifier.length, token.as.identifier.str);
        break;
    default:
        break;
    }
}

int main(void) {
    char buffer[REPL_BUFFER_LEN];
    while (true) {
        if (!fgets(buffer, REPL_BUFFER_LEN, stdin)) {
            break;
        }

        Lexer lexer;
        lexer_init(&lexer, buffer, strlen(buffer));

        Token next = lexer_next(&lexer);
        while (next.type != TOK_EOF) {
            print_token(next);
            next = lexer_next(&lexer);
        }
    }
}
