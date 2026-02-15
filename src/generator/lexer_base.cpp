#include "lexer_base.hpp"
#include <iostream>
#include <ostream>
#include <fstream>

namespace cream {

LexerWriter::LexerWriter(const std::shared_ptr<TokensNode> &node) {
    parse(node);
}
void LexerWriter::error(const std::string &msg) {
    std::cerr << "LexerWriter Error: " << msg << std::endl;
    has_err = true;
}
void LexerWriter::parse(const std::shared_ptr<TokensNode> &node) {
    size_t i = 1;
    for (const auto& [name, tkn] : node->tokens) {
        enums += '\t' + name + " = " + std::to_string(i) + ",\n";
        if (tkn->kind != ASTKind::Token) {
            error("the tokenDeclNode's kind must be TokenDecl");
            return;
        }
        auto tk = std::static_pointer_cast<TokenDeclNode>(tkn);
        std::string formatter = "\t";
        std::string cur_case = formatter + "if (";

        switch (auto &prefix = tk->prefix; prefix.type) {
        case TokenType::Char: {
            cur_case += "this->src[this->pos] == '" + prefix.value + "') {\n";
            break;
        }
        case TokenType::KW_ALPHA:
        case TokenType::KW_DIGIT: {
            cur_case += "is" + prefix.value + "(this->src[this->pos])) {\n";
            break;
        }
        default: {
            error("the TokenDecl can not be `" + prefix.value + "`");
            return;
        }
        }
        formatter += '\t';
        cur_case += formatter + "auto str = std::string(1, src[pos]); advance();\n";

        auto& body = tk->body;
        if (body.size()) {
            cur_case += formatter + "while (";
            for ( const auto& tb: body) {
                switch (tb.type) {
                case TokenType::Char: {
                    cur_case += "this->src[this->pos] == '" + tb.value + "'";
                    break;
                }
                case TokenType::KW_ALPHA:
                case TokenType::KW_DIGIT: {
                    cur_case += "is" + tb.value + "(this->src[this->pos])";
                    break;
                }
                default: {
                    error("the TokenDeclBody can not be `" + tb.value + "`");
                    return;
                }
                }
                cur_case += " ||";
            }
            cur_case.pop_back();
            cur_case.pop_back();

            cur_case += ") {\n";
            formatter += '\t';
            cur_case += formatter + "str += src[pos]; advance();\n";
            formatter.pop_back();
            cur_case += formatter + "}\n";

        }
        cur_case += formatter + "return {TokenType::" + name + ", str, line, col};\n";
        formatter.pop_back();
        cur_case += formatter + "}\n";
        cur_case += "\n";
        next_token_switch += cur_case;
        i++;
    }
}

void LexerWriter::write_file(const std::filesystem::path &filename) const {
    std::filesystem::create_directories(filename);
    std::ofstream file(filename / "lexer.hpp");
    file <<
R"(#pragma once
#include <string>
#include <vector>
#include <unordered_map>

enum class TokenType {
)";
    file << "\tEndOfFile = 0,";
    file << enums;
    file << "};\n";
    file << lexer_base_head;
    file.close();
    std::ofstream f2(filename /  "lexer.cpp");
    f2 << "#include \"lexer.hpp\"\n\n";
    f2 <<
R"(void Lexer::advance() {
    if (this->pos < this->src.size()) {
        if (this->src[this->pos] == '\n') {
            this->line++; this->col = 1;
        }
        else this->col++;
        this->pos++;
    }
}
)";
    f2 <<
R"(Token Lexer::next_token() {
    while (isspace(this->src[this->pos]) && this->pos < this->src.size()) {
         advance();
    }
    if (this->pos >= this->src.size()) {
        return {TokenType::EndOfFile, "", this->line, this->col};
    }
)";
    f2 << next_token_switch << "}\n";
    f2.close();
}



}
