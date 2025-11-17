#ifndef TOKEN_H
#define TOKEN_H

#include <stddef.h>
#include <stdint.h>

typedef enum Token_Type {
    TOK_EOF,

    TOK_LEFT_PAREN,
    TOK_RIGHT_PAREN,
    TOK_LEFT_BRACKET,
    TOK_RIGHT_BRACKET,
    TOK_LEFT_BRACE,
    TOK_RIGHT_BRACE,

    TOK_DOT,
    TOK_COMMA,
    TOK_COLON,
    TOK_SEMICOLON,
    TOK_PLUS,
    TOK_MINUS,
    TOK_STAR,
    TOK_SLASH,

    TOK_EQUAL,
    TOK_EQUAL_EQUAL,
    TOK_BANG,
    TOK_BANG_EQUAL,
    TOK_LESS,
    TOK_LESS_EQUAL,
    TOK_GREATER,
    TOK_GREATER_EQUAL,

    TOK_NUMBER,

    TOK_IDENTIFIER,
    TOK_TRUE,
    TOK_FALSE,
    TOK_AND,
    TOK_OR,
    TOK_IF,
    TOK_ELSE,
    TOK_WHILE,

    TOK_ERROR,
} Token_Type;

typedef struct Token {
    Token_Type type;
    size_t line;
    size_t column;

    union Token_Union {
        struct Token_Number {
            int32_t value;
        } number;

        struct Token_Error {
            const char *message;
        } error;

        struct Token_Identifier {
            const char *str;
            size_t length;
        } identifier;
    } as;
} Token;

Token make_symbol_token(size_t line, size_t column, Token_Type type);
Token make_number_token(size_t line, size_t column, int32_t value);
Token make_error_token(size_t line, size_t column, const char *message);
Token make_identifier_token(size_t line, size_t column, const char *str, size_t length);

#endif /* TOKEN_H */
