#pragma once
#include <string>
#include <filesystem>

#include "../ast.hpp"

namespace cream {
static const inline std::string lexer_base_head =
R"(
struct Token {
    TokenType type;
    std::string text;
    size_t line, col;
};
class Lexer {
    std::string src;
    size_t pos{0}, line{1}, col{1};
public:
    explicit Lexer(const std::string source) : src(std::move(source)) {}
    void advance();
    Token next_token();  
    std::vector<Token> tokenize(std::string& source);
};
)";
class LexerWriter {
    std::string enums;
    std::string next_token_switch;
    volatile bool has_err{false};
public:
    explicit LexerWriter(const std::shared_ptr<TokensNode> &node);

    void error(const std::string &msg);

    void parse(const std::shared_ptr<TokensNode> &node);
    void write_file(const std::filesystem::__cxx11::path &filename) const;
};


}
