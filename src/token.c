#include "token.h"

Token make_symbol_token(size_t line, size_t column, Token_Type type) {
    return (Token){
        .line = line,
        .column = column,
        .type = type,
    };
}

Token make_number_token(size_t line, size_t column, int32_t value) {
    return (Token){
        .line = line,
        .column = column,
        .type = TOK_NUMBER,
        .as.number.value = value,
    };
}

Token make_error_token(size_t line, size_t column, const char *message) {
    return (Token){
        .line = line,
        .column = column,
        .type = TOK_ERROR,
        .as.error.message = message,
    };
}

Token make_identifier_token(size_t line, size_t column, const char *str, size_t length) {
    return (Token){
        .line = line,
        .column = column,
        .as.identifier =
            {
                .str = str,
                .length = length,
            },
    };
}
