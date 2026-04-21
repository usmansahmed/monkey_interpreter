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

TEST_CASE("parse operators and comparison tokens") {
  using namespace monkey_interpreter;

  Lexer l("!-/*5;\n"
          "5 < 10 > 5;");

  auto expected = std::to_array<Token>({

      {TokenType::Bang, "!"},
      {TokenType::Minus, "-"},
      {TokenType::Slash, "/"},
      {TokenType::Asterisk, "*"},
      {TokenType::Int, "5"},
      {TokenType::Semicolon, ";"},

      {TokenType::Int, "5"},
      {TokenType::Lt, "<"},
      {TokenType::Int, "10"},
      {TokenType::Gt, ">"},
      {TokenType::Int, "5"},
      {TokenType::Semicolon, ";"},

      {TokenType::End, ""}});

  for (auto &i : expected) {
    Token tok = l.next_token();
    CHECK(tok.type == i.type);
    CHECK(tok.literal == i.literal);
  }
}

TEST_CASE("parse if else and return statements") {
  using namespace monkey_interpreter;

  Lexer l("if (5 < 10) {\n"
          "return true;\n"
          "} else {\n"
          "return false;\n"
          "}");

  auto expected = std::to_array<Token>({{TokenType::If, "if"},
                                        {TokenType::LParen, "("},
                                        {TokenType::Int, "5"},
                                        {TokenType::Lt, "<"},
                                        {TokenType::Int, "10"},
                                        {TokenType::RParen, ")"},
                                        {TokenType::LBrace, "{"},

                                        {TokenType::Return, "return"},
                                        {TokenType::True, "true"},
                                        {TokenType::Semicolon, ";"},

                                        {TokenType::RBrace, "}"},
                                        {TokenType::Else, "else"},
                                        {TokenType::LBrace, "{"},

                                        {TokenType::Return, "return"},
                                        {TokenType::False, "false"},
                                        {TokenType::Semicolon, ";"},

                                        {TokenType::RBrace, "}"},
                                        {TokenType::End, ""}});

  for (auto &i : expected) {
    Token tok = l.next_token();
    CHECK(tok.type == i.type);
    CHECK(tok.literal == i.literal);
  }
}

TEST_CASE("parse equality and inequality operators") {
  using namespace monkey_interpreter;

  Lexer l("10 == 10;\n"
          "10 != 9;");

  auto expected = std::to_array<Token>({{TokenType::Int, "10"},
                                        {TokenType::Equal, "=="},
                                        {TokenType::Int, "10"},
                                        {TokenType::Semicolon, ";"},

                                        {TokenType::Int, "10"},
                                        {TokenType::NotEqual, "!="},
                                        {TokenType::Int, "9"},
                                        {TokenType::Semicolon, ";"},

                                        {TokenType::End, ""}});

  for (auto &i : expected) {
    Token tok = l.next_token();
    CHECK(tok.type == i.type);
    CHECK(tok.literal == i.literal);
  }
}