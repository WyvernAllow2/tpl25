#include "lexer.h"

#include <assert.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>

#define ARRAY_LEN(x) (sizeof(x) / sizeof((x)[0]))

static size_t get_column(const Lexer *lexer) {
    return (lexer->start - lexer->line_start) + 1;
}

static Token make_symbol_token(const Lexer *lexer, Token_Type type) {
    return (Token){
        .line = lexer->line,
        .column = get_column(lexer),
        .type = type,
    };
}

static Token make_number_token(const Lexer *lexer, int32_t value) {
    return (Token){
        .line = lexer->line,
        .column = get_column(lexer),
        .type = TOK_NUMBER,
        .as.number.value = value,
    };
}

static Token make_error_token(const Lexer *lexer, const char *message) {
    return (Token){
        .line = lexer->line,
        .column = get_column(lexer),
        .type = TOK_ERROR,
        .as.error.message = message,
    };
}

static Token make_identifier_token(const Lexer *lexer, const char *str, size_t length) {
    return (Token){
        .line = lexer->line,
        .column = get_column(lexer),
        .type = TOK_IDENTIFIER,
        .as.identifier =
            {
                .str = str,
                .length = length,
            },
    };
}

static bool is_at_end(const Lexer *lexer) {
    return lexer->current >= lexer->source_len;
}

static char curr(const Lexer *lexer) {
    assert(lexer->current < lexer->source_len);
    return lexer->source[lexer->current];
}

static void advance(Lexer *lexer) {
    assert(lexer->current < lexer->source_len);
    lexer->current++;
}

static bool match(Lexer *lexer, char next) {
    if (curr(lexer) == next) {
        advance(lexer);
        return true;
    }

    return false;
}

static void skip_whitespace(Lexer *lexer) {
    while (!is_at_end(lexer)) {
        char c = curr(lexer);
        switch (c) {
        case ' ':
        case '\r':
        case '\t':
            advance(lexer);
            break;
        case '\n':
            advance(lexer);
            lexer->line++;
            lexer->line_start = lexer->current;
            break;
        case '#':
            while (!is_at_end(lexer) && curr(lexer) != '\n') {
                advance(lexer);
            }
            break;
        default:
            return;
        }
    }
}

static Token lex_number(Lexer *lexer) {
    int32_t value = 0;
    while (!is_at_end(lexer) && isdigit(curr(lexer))) {
        int32_t digit = curr(lexer) - '0';
        value = value * 10 + digit;
        advance(lexer);
    }

    return make_number_token(lexer, value);
}

typedef struct Keyword_Pair {
    const char *str;
    size_t length;
    Token_Type token;
} Keyword_Pair;

/* clang-format off */
static const Keyword_Pair KEYWORD_PAIRS[] = {
    {"true", 4, TOK_TRUE},
    {"false", 5, TOK_FALSE},
    {"and", 3, TOK_AND},
    {"or", 2, TOK_OR},
    {"if", 2, TOK_IF},
    {"else", 4, TOK_ELSE},
    {"while", 5, TOK_WHILE},
};
/* clang-format on */

static bool is_valid_in_identifier(char c) {
    return c == '_' || isalnum(c);
}

static Token lex_identifier(Lexer *lexer) {
    while (!is_at_end(lexer) && is_valid_in_identifier(curr(lexer))) {
        advance(lexer);
    }

    const char *str = &lexer->source[lexer->start];
    size_t length = lexer->current - lexer->start;

    for (size_t i = 0; i < ARRAY_LEN(KEYWORD_PAIRS); i++) {
        const Keyword_Pair *pair = &KEYWORD_PAIRS[i];
        if (pair->length == length && memcmp(str, pair->str, length) == 0) {
            return make_symbol_token(lexer, pair->token);
        }
    }

    return make_identifier_token(lexer, str, length);
}

void lexer_init(Lexer *lexer, const char *source, size_t source_len) {
    assert(lexer != NULL);
    assert(source != NULL);

    *lexer = (Lexer){
        .source = source,
        .source_len = source_len,
        .start = 0,
        .current = 0,
        .line = 1,
        .line_start = 0,
    };
}

Token lexer_next(Lexer *lexer) {
    assert(lexer != NULL);

    skip_whitespace(lexer);
    lexer->start = lexer->current;

    if (is_at_end(lexer)) {
        return make_symbol_token(lexer, TOK_EOF);
    }

    char c = curr(lexer);
    if (isdigit(c)) {
        return lex_number(lexer);
    }

    if (is_valid_in_identifier(c)) {
        return lex_identifier(lexer);
    }

    advance(lexer);
    switch (c) {
    case '(':
        return make_symbol_token(lexer, TOK_LEFT_PAREN);
    case ')':
        return make_symbol_token(lexer, TOK_RIGHT_PAREN);
    case '[':
        return make_symbol_token(lexer, TOK_LEFT_BRACKET);
    case ']':
        return make_symbol_token(lexer, TOK_RIGHT_BRACKET);
    case '{':
        return make_symbol_token(lexer, TOK_LEFT_BRACE);
    case '}':
        return make_symbol_token(lexer, TOK_RIGHT_BRACE);
    case '.':
        return make_symbol_token(lexer, TOK_DOT);
    case ',':
        return make_symbol_token(lexer, TOK_COMMA);
    case ':':
        return make_symbol_token(lexer, TOK_COLON);
    case ';':
        return make_symbol_token(lexer, TOK_SEMICOLON);
    case '+':
        return make_symbol_token(lexer, TOK_PLUS);
    case '-':
        return make_symbol_token(lexer, TOK_MINUS);
    case '*':
        return make_symbol_token(lexer, TOK_STAR);
    case '/':
        return make_symbol_token(lexer, TOK_SLASH);
    case '=':
        if (match(lexer, '=')) {
            return make_symbol_token(lexer, TOK_EQUAL_EQUAL);
        } else {
            return make_symbol_token(lexer, TOK_EQUAL);
        }
    case '!':
        if (match(lexer, '=')) {
            return make_symbol_token(lexer, TOK_BANG_EQUAL);
        } else {
            return make_symbol_token(lexer, TOK_BANG);
        }
    case '<':
        if (match(lexer, '=')) {
            return make_symbol_token(lexer, TOK_LESS_EQUAL);
        } else {
            return make_symbol_token(lexer, TOK_LESS);
        }
    case '>':
        if (match(lexer, '=')) {
            return make_symbol_token(lexer, TOK_GREATER_EQUAL);
        } else {
            return make_symbol_token(lexer, TOK_GREATER);
        }
    }

    return make_error_token(lexer, "Unknown character");
}
