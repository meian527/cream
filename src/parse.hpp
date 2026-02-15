//
// Created by geguj on 2026/2/14.
//

#pragma once
#include <memory>
#include <vector>

#include "ast.hpp"
#include "token.hpp"

namespace cream {

class Parser {
    volatile bool has_err{false};
    std::vector<Token> tokens;
    size_t pos{0};
    bool match(TokenType token);

    void error(const std::string &msg);

    void consume(TokenType token);

    std::shared_ptr<ASTNode> parse_token();

    void advance();

    Token &cur();

public:
    explicit Parser(const std::vector<Token> &tokens) : tokens(tokens) {}
    std::shared_ptr<TokensNode> parse_tokens();
};

}
