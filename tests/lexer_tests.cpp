#include "monkey_interpreter/lexer.hpp"
#include <catch2/catch_test_macros.hpp>

#include <array>
#include <numeric>

TEST_CASE("parse simple single character tokens") {
  using namespace monkey_interpreter;
  Lexer l("=+(){},;");
  auto expected = std::to_array<Token>({{TokenType::Assign, "="},
                                        {TokenType::Plus, "+"},
                                        {TokenType::LParen, "("},
                                        {TokenType::RParen, ")"},
                                        {TokenType::LBrace, "{"},
                                        {TokenType::RBrace, "}"},
                                        {TokenType::Comma, ","},
                                        {TokenType::Semicolon, ";"},
                                        {TokenType::End, ""}});

  for (auto &i : expected) {
    Token tok = l.next_token();
    CHECK(tok.type == i.type);
    CHECK(tok.literal == i.literal);
  }
}