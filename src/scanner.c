// ~keep Modified by tree-sitter-language-pack (see NOTICE): adds scan_spaced_operator.
#include "tree_sitter/parser.h"
#include <wctype.h>

enum TokenType {
    TEXT_LITERAL_BEGIN,
    TEXT_LITERAL_CONTENT,
    TEXT_LITERAL_END,
    BLOCK_COMMENT,
    LINE_COMMENT,
    DOC_COMMENT,
    SPACED_GT,
    SPACED_LT,
    SPACED_SHR,
};

// The scanner keeps no state: the parser says whether it is inside a text literal.
void *tree_sitter_motoko_external_scanner_create(void) { return NULL; }

void tree_sitter_motoko_external_scanner_destroy(void *payload) {}

unsigned tree_sitter_motoko_external_scanner_serialize(void *payload, char *buffer) { return 0; }

void tree_sitter_motoko_external_scanner_deserialize(void *payload, const char *buffer, unsigned length) {}

static void advance(TSLexer *lexer) {
    lexer->advance(lexer, false);
}

// ~keep Binary `>`, `<` and `>>` (upstream's " > ", " < " and " >>" tokens). Called after
// ~keep whitespace was skipped, so the token holds only the operator. `>`/`<` also need
// ~keep whitespace after them, and `>>` must not be the start of `>>=`.
static bool scan_spaced_operator(TSLexer *lexer, const bool *valid_symbols) {
    if (lexer->lookahead == '<' && valid_symbols[SPACED_LT]) {
        advance(lexer);
        if (!iswspace(lexer->lookahead)) {
            return false;
        }
        lexer->result_symbol = SPACED_LT;
        return true;
    }
    if (lexer->lookahead != '>' || !(valid_symbols[SPACED_GT] || valid_symbols[SPACED_SHR])) {
        return false;
    }
    advance(lexer);
    if (lexer->lookahead == '>') {
        if (!valid_symbols[SPACED_SHR]) {
            return false;
        }
        advance(lexer);
        if (lexer->lookahead == '=') {
            return false;
        }
        lexer->result_symbol = SPACED_SHR;
        return true;
    }
    if (!valid_symbols[SPACED_GT] || !iswspace(lexer->lookahead)) {
        return false;
    }
    lexer->result_symbol = SPACED_GT;
    return true;
}

// The lexer is inside a text literal, where `//` and white space are content.
static bool scan_text(TSLexer *lexer) {
    if (lexer->lookahead == '"') {
        advance(lexer);
        lexer->result_symbol = TEXT_LITERAL_END;
        return true;
    }
    bool has_content = false;
    while (!lexer->eof(lexer) && lexer->lookahead != '"' && lexer->lookahead != '\\') {
        advance(lexer);
        has_content = true;
    }
    lexer->result_symbol = TEXT_LITERAL_CONTENT;
    return has_content;
}

// ~keep Block comments nest. The lexer is past the opening `/*`; an unterminated comment runs to
// ~keep the end of the file.
static void scan_block_comment(TSLexer *lexer) {
    unsigned depth = 1;
    while (depth > 0 && !lexer->eof(lexer)) {
        int32_t c = lexer->lookahead;
        advance(lexer);
        if (c == '*' && lexer->lookahead == '/') {
            advance(lexer);
            depth--;
        } else if (c == '/' && lexer->lookahead == '*') {
            advance(lexer);
            depth++;
        }
    }
}

// The lexer is on a `/`.
static bool scan_comment(TSLexer *lexer, const bool *valid_symbols) {
    advance(lexer);
    if (lexer->lookahead == '*') {
        advance(lexer);
        scan_block_comment(lexer);
        lexer->result_symbol = BLOCK_COMMENT;
        return valid_symbols[BLOCK_COMMENT];
    }
    if (lexer->lookahead != '/') {
        return false;
    }
    advance(lexer);
    lexer->result_symbol = lexer->lookahead == '/' ? DOC_COMMENT : LINE_COMMENT;
    while (!lexer->eof(lexer) && lexer->lookahead != '\n') {
        advance(lexer);
    }
    return valid_symbols[lexer->result_symbol];
}

bool tree_sitter_motoko_external_scanner_scan(void *payload, TSLexer *lexer, const bool *valid_symbols) {
    // Error recovery marks every token valid, both ends of a text literal included.
    if (valid_symbols[TEXT_LITERAL_END] && !valid_symbols[TEXT_LITERAL_BEGIN]) {
        return scan_text(lexer);
    }

    bool skipped_space = false;
    while (!lexer->eof(lexer) && iswspace(lexer->lookahead)) {
        lexer->advance(lexer, true);
        skipped_space = true;
    }

    if (skipped_space && scan_spaced_operator(lexer, valid_symbols)) {
        return true;
    }

    if (valid_symbols[TEXT_LITERAL_BEGIN] && lexer->lookahead == '"') {
        advance(lexer);
        lexer->result_symbol = TEXT_LITERAL_BEGIN;
        return true;
    }

    if (lexer->lookahead == '/') {
        return scan_comment(lexer, valid_symbols);
    }

    return false;
}
