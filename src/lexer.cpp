#include "monkey_interpreter/lexer.hpp"

namespace monkey_interpreter {

void Lexer::read_char() {

  if (next_pos_ >= input_.size()) {
    chr_ = 0;
  } else {
    chr_ = input_[next_pos_];
  }
  curr_pos_ = next_pos_;
  ++next_pos_;
}

Token Lexer::next_token() {
  Token tok;
  switch (chr_) {
  case '=':
    tok.type = TokenType::Assign;
    tok.literal = chr_;
    break;
  case ';':
    tok.type = TokenType::Semicolon;
    tok.literal = chr_;
    break;
  case '(':
    tok.type = TokenType::LParen;
    tok.literal = chr_;
    break;
  case ')':
    tok.type = TokenType::RParen;
    tok.literal = chr_;
    break;
  case ',':
    tok.type = TokenType::Comma;
    tok.literal = chr_;
    break;
  case '+':
    tok.type = TokenType::Plus;
    tok.literal = chr_;
    break;
  case '{':
    tok.type = TokenType::LBrace;
    tok.literal = chr_;
    break;
  case '}':
    tok.type = TokenType::RBrace;
    tok.literal = chr_;
    break;
  case 0:
    tok.type = TokenType::End;
    tok.literal = "";
    break;
  }

  read_char();
  return tok;
}

} // namespace monkey_interpreter