#pragma once

#include <cstdint>
#include <string>

namespace monkey_interpreter {

enum class TokenType : std::uint8_t {
  Illegal,
  End,
  Ident,
  Int,
  Assign,
  Plus,
  Comma,
  Semicolon,
  LParen,
  RParen,
  LBrace,
  RBrace,
  Function,
  Let
};

struct Token {
  TokenType type;
  std::string literal;
};

class Lexer {
public:
  Lexer(std::string input) : input_(std::move(input)) { read_char(); }
  void read_char();
  Token next_token();

private:
  std::string input_;
  std::size_t curr_pos_{};
  std::size_t next_pos_{};
  char chr_;
};
} // namespace monkey_interpreter