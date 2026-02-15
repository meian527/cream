#pragma once
#include <string>
#include <unordered_map>
#include <utility>

namespace cream {

enum class TokenType {
    Identifier,
    Dollar,
    String, Char, Ellipsis, Dot,
    Unknown,
    LParen, RParen,
    LBrace, RBrace,
    LBracket, RBracket,
    Comma, Semicolon, Assign, OR,
    End_of_File,

    KW_NULL,
    KW_TOKENS, KW_GRAMMARS, KW_NODES, KW_DIGIT, KW_ALPHA,
    KW_DECLARE,
    KW_TOKEN,
};

const inline std::pmr::unordered_map<std::string, TokenType> keywords = {
    {"alpha", TokenType::KW_ALPHA},
    {"digit", TokenType::KW_DIGIT},
    {"Nodes", TokenType::KW_NODES},
    {"Tokens", TokenType::KW_TOKENS},
    {"Token", TokenType::KW_TOKEN},
    {"Grammars", TokenType::KW_GRAMMARS},
    {"null", TokenType::KW_NULL},
};
struct Token {
    TokenType type;
    std::string value;
    size_t line{}, col{};

    Token(const TokenType t, std::string v, const size_t l, const size_t c)
        : type(t), value(std::move(v)), line(l), col(c) {}
    Token() = default;
};

}
