#pragma once
#include "token.hpp"
#include <utility>
#include <vector>


namespace cream {

class Tokenizer {
    std::string src;
    size_t pos{0}, line{1}, col{1};
public:
    explicit Tokenizer(std::string source) : src(std::move(source)) {}

    void advance() {
        if (pos < src.size()) {
            if (src[pos] == '\n') {
                line++;
                col = 1;
            } else {
                col++;
            }
            pos++;
        }
    }
    Token nextToken() {
        re_lex:
        while (pos < src.size() && isspace(src[pos])) {
            if (src[pos] == '\n') {
                line++;
                col = 1;
            } else {
                col++;
            }
            pos++;
        }

        if (pos >= src.size()) {
            return {TokenType::End_of_File, "", line, col};
        }
        switch (src[pos]) {
            case '$':
                advance();
                return {TokenType::Dollar, "$", line, col - 1};
            case '"': {
                size_t startCol = col;
                advance(); 
                std::string strVal;
                while (pos < src.size() && src[pos] != '"') {
                    strVal += src[pos];
                    advance();
                }
                if (pos < src.size() && src[pos] == '"') {
                    advance();
                    return {TokenType::String, strVal, line, startCol};
                }
                return {TokenType::Unknown, strVal, line, startCol};
            }
            case '(': advance(); return {TokenType::LParen, "(", line, col - 1};
            case ')': advance(); return {TokenType::RParen, ")", line, col - 1};
            case '{': advance(); return {TokenType::LBrace, "{", line, col - 1};
            case '}': advance(); return {TokenType::RBrace, "}", line, col - 1};
            case '[': advance(); return {TokenType::LBracket, "[", line, col - 1};
            case ']': advance(); return {TokenType::RBracket, "]", line, col - 1};
            case ',': advance(); return {TokenType::Comma, ",", line, col - 1};
            case ';': advance(); return {TokenType::Semicolon, ";", line, col - 1};
            case '=': advance(); return {TokenType::Assign, "=", line, col - 1};
            case '.': {
                advance();
                if (src[pos] == '.' || src[pos + 1] == '.') {
                    advance();
                    advance();
                    return {TokenType::Ellipsis, "...", line, col};
                }
                return {TokenType::Dot, ".", line, col};
            }
            case '|': {
                advance();
                if (src[pos] == '|') {
                    advance();
                    return {TokenType::OR, "||", line, col - 1};
                }
                return {TokenType::Unknown, "|", line, col - 1};
            }
            case '\'': {
                advance();
                std::string strVal(1, src[pos]);
                advance();
                if (src[pos] != '\'') {
                    throw std::invalid_argument("Invalid character '\''");
                }
                advance();
                return {TokenType::Char, strVal, line, col};
            }
            case '#': {
                advance();
                if (src[pos] == '#' || src[pos + 1] == '#') {
                    advance();
                    advance();
                    while (pos < src.size()) {
                        if (src[pos] == '#' && src[pos + 1] == '#' && src[pos + 2] == '#') {
                            advance();
                            advance();
                            advance();
                            break;
                        }
                        advance();
                    }
                } else while (pos < src.size() && src[pos] != '\n') advance();
                goto re_lex;
            }
            default:
                if (isalpha(src[pos]) || src[pos] == '_') {
                    size_t startCol = col;
                    std::string ident;
                    while (pos < src.size() && (isalnum(src[pos]) || src[pos] == '_')) {
                        ident += src[pos];
                        advance();
                    }
                    if (const auto it = keywords.find(ident); it != keywords.end()) {
                        return {it->second, ident, line, startCol};
                    }
                    return {TokenType::Identifier, ident, line, startCol};
                }
                // Unknown character
                const char unknownChar = src[pos];
                advance();
                return {TokenType::Unknown, std::string(1, unknownChar), line, col - 1};
            }
    }

    std::vector<Token> tokenize() {
        std::vector<Token> tokens;
        while (pos < src.size()) {
            tokens.push_back(nextToken());
        }
        return tokens;
    }
};
}