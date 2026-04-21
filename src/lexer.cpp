#include "monkey_interpreter/lexer.hpp"

#include <algorithm>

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
  skip_whitespace();
  switch (chr_) {
  case '=':
    if (peekChar() == '=') {
      read_char();
      tok.type = TokenType::Equal;
      tok.literal = {chr_, chr_};
    } else {
      tok.type = TokenType::Assign;
      tok.literal = chr_;
    }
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
  case '-':
    tok.type = TokenType::Minus;
    tok.literal = chr_;
    break;
  case '!':
    if (peekChar() == '=') {
      char chr = chr_;
      read_char();
      tok.type = TokenType::NotEqual;
      tok.literal = {chr, chr_};
    } else {
      tok.type = TokenType::Bang;
      tok.literal = chr_;
    }
    break;
  case '/':
    tok.type = TokenType::Slash;
    tok.literal = chr_;
    break;
  case '*':
    tok.type = TokenType::Asterisk;
    tok.literal = chr_;
    break;
  case '<':
    tok.type = TokenType::Lt;
    tok.literal = chr_;
    break;
  case '>':
    tok.type = TokenType::Gt;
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
  default:
    if (is_letter(chr_)) {
      auto ident = read_if([this](auto c) { return is_letter(c); });
      auto type = lookup_ident(ident);
      return {type, ident};
    } else if (is_digit(chr_)) {
      auto ident = read_if([this](auto c) { return is_digit(c); });
      return {TokenType::Int, ident};
    } else {
      return {TokenType::Illegal, std::string{chr_}};
    }
  }

  read_char();
  return tok;
}

std::string Lexer::read_if(auto func) {
  size_t pos{curr_pos_};
  while (func(chr_)) {
    read_char();
  }
  return input_.substr(pos, curr_pos_ - pos);
}

TokenType Lexer::lookup_ident(std::string_view ident) const {
  auto it = std::ranges::find_if(
      keywords, [ident](const auto &p) { return p.first == ident; });

  if (it != keywords.end()) {
    return it->second;
  } else {
    return TokenType::Ident;
  }
}

} // namespace monkey_interpreter