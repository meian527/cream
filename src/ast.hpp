#pragma once
#include <memory>
#include <vector>

#include "token.hpp"

namespace cream {
enum class ASTKind {
    Token, Tokens, Node, Nodes
};
struct ASTNode {
    ASTKind kind;
    explicit ASTNode(const ASTKind kind) : kind(kind) {}
};

struct TokenDeclNode : ASTNode {
    Token prefix;
    std::vector<Token> body;
    explicit TokenDeclNode(Token prefix, std::vector<Token> body) : ASTNode(ASTKind::Token), prefix(std::move(prefix)), body(std::move(body)) {}
};
struct TokensNode : ASTNode {
    std::unordered_map<std::string, std::shared_ptr<ASTNode>> tokens; // use TokenDeclNode

    explicit TokensNode(std::unordered_map<std::string, std::shared_ptr<ASTNode>> tokens) : ASTNode(ASTKind::Tokens), tokens(std::move(tokens)) {}
};
struct NodeDeclNode : ASTNode {
    std::string name;
    std::unordered_map<std::string, std::string> fields;

    explicit NodeDeclNode(std::string name, std::unordered_map<std::string, std::string> fields) : ASTNode(ASTKind::Node),
        name(std::move(name)), fields(std::move(fields)) {}
};
struct NodesNode : ASTNode {
    std::vector<std::shared_ptr<ASTNode>> nodes; // use NodeDeclNode

    explicit NodesNode(std::vector<std::shared_ptr<ASTNode>> nodes) : ASTNode(ASTKind::Nodes), nodes(std::move(nodes)) {}
};
struct GrammarDeclNode : ASTNode {
    std::string name;

};

}