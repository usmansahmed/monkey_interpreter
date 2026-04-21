#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>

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
  std::string read_if(auto);
  TokenType lookup_ident(std::string_view ident) const;

  bool is_letter(char chr) const noexcept {
    if ((chr >= 'a' && chr <= 'z') || (chr >= 'A' && chr <= 'Z') ||
        chr == '_') {
      return true;
    }
    return false;
  }
  bool is_digit(char chr) const noexcept {
    if (chr >= '0' && chr <= '9') {
      return true;
    }
    return false;
  }
  void skip_whitespace() {
    while (chr_ == ' ' || chr_ == '\t' || chr_ == '\n' || chr_ == '\r') {
      read_char();
    }
  }

private:
  std::string input_;
  std::size_t curr_pos_{};
  std::size_t next_pos_{};
  char chr_;

  static constexpr std::array keywords{
      std::pair<std::string_view, TokenType>{"fn", TokenType::Function},
      std::pair<std::string_view, TokenType>{"let", TokenType::Let}};
};
} // namespace monkey_interpreter