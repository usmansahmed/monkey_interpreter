#include "monkey_interpreter/lexer.hpp"
#include <catch2/catch_test_macros.hpp>

#include <array>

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

TEST_CASE("parse some keywords, identifiers and whitespaces") {
  using namespace monkey_interpreter;
  Lexer l("let five = 5;\nlet ten = 10;\nlet add = fn(x, y) {\n\tx + "
          "y;\n};\nlet result = add(five, ten);");
  auto expected = std::to_array<Token>(
      {{TokenType::Let, "let"},     {TokenType::Ident, "five"},
       {TokenType::Assign, "="},    {TokenType::Int, "5"},
       {TokenType::Semicolon, ";"}, {TokenType::Let, "let"},
       {TokenType::Ident, "ten"},   {TokenType::Assign, "="},
       {TokenType::Int, "10"},      {TokenType::Semicolon, ";"},
       {TokenType::Let, "let"},     {TokenType::Ident, "add"},
       {TokenType::Assign, "="},    {TokenType::Function, "fn"},
       {TokenType::LParen, "("},    {TokenType::Ident, "x"},
       {TokenType::Comma, ","},     {TokenType::Ident, "y"},
       {TokenType::RParen, ")"},    {TokenType::LBrace, "{"},
       {TokenType::Ident, "x"},     {TokenType::Plus, "+"},
       {TokenType::Ident, "y"},     {TokenType::Semicolon, ";"},
       {TokenType::RBrace, "}"},    {TokenType::Semicolon, ";"},
       {TokenType::Let, "let"},     {TokenType::Ident, "result"},
       {TokenType::Assign, "="},    {TokenType::Ident, "add"},
       {TokenType::LParen, "("},    {TokenType::Ident, "five"},
       {TokenType::Comma, ","},     {TokenType::Ident, "ten"},
       {TokenType::RParen, ")"},    {TokenType::Semicolon, ";"},
       {TokenType::End, ""}});

  for (auto &i : expected) {
    Token tok = l.next_token();
    CHECK(tok.type == i.type);
    CHECK(tok.literal == i.literal);
  }
}