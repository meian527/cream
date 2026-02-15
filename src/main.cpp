#include <filesystem>
#include <iostream>
#include <fstream>
#include "lex.hpp"
#include "parse.hpp"
#include "generator/lexer_base.hpp"

int main(int argc, char** argv) {
    std::filesystem::path p = argv[1];
    std::ifstream file(p);

    cream::Tokenizer t(std::string{std::istreambuf_iterator{file}, std::istreambuf_iterator<char>{}});
    cream::LexerWriter(cream::Parser(t.tokenize()).parse_tokens()).write_file(
        (p.parent_path() / "cream-out").string());
    return 0;
}
