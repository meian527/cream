//
// Created by geguj on 2026/2/14.
//

#include "parse.hpp"

#include <iostream>
#include <ostream>

namespace cream {
void Parser::advance() {
    pos++;
}
Token& Parser::cur() {
    return tokens.at(pos);
}
bool Parser::match(const TokenType token) {
    return cur().type == token;
}
void Parser::error(const std::string& msg) {
    std::cerr << "Error: " << msg << " at " << std::to_string(cur().line) << ":" << std::to_string(cur().col) << std::endl;
    has_err = true;
}
void Parser::consume(const TokenType token) {
    if (match(token)) advance();
    else error("expected token type: " + std::to_string((int)token));
}
#define check_token_def \
    if (!(match(TokenType::Char) || match(TokenType::KW_ALPHA) || match(TokenType::KW_DIGIT))) {\
        error("unknown token: " + prefix.value + " should be `alpha` `digit` or `charactor token`");\
        return nullptr;\
    }
std::shared_ptr<ASTNode> Parser::parse_token() {
    Token prefix = cur();
    check_token_def
    advance();
    consume(TokenType::LBracket);
    std::vector<Token> tks;
    while (!match(TokenType::RBracket)) {
        check_token_def
        tks.push_back(cur());
        advance();
        if (match(TokenType::RBracket)) break;
        consume(TokenType::Comma);
    }
    // std::cout << tks.size() << std::endl;
    // for (const auto& token : tks) {
    //     std::cout << token.value << std::endl;
    // }
    advance();
    return std::make_shared<TokenDeclNode>(prefix, tks);
}
std::shared_ptr<TokensNode> Parser::parse_tokens() {
    std::unordered_map<std::string, std::shared_ptr<ASTNode>> tks;
    consume(TokenType::KW_TOKENS);
    consume(TokenType::LBrace);
    while (!match(TokenType::RBrace)) {
        if (!match(TokenType::Identifier)) error("expected identifier");
        auto name = cur().value;
        advance();
        consume(TokenType::Assign);
        tks[name] = parse_token();
        if (match(TokenType::RBrace)) break;
        consume(TokenType::Comma);
    }
    advance();
    return std::make_shared<TokensNode>(std::move(tks));
}

}
