#include "monkey_interpreter/lexer.hpp"

#include <format>
#include <iostream>
#include <string>

int main() {

  std::cout << "Monkey Interpreter!\n";
  std::cout << ">>";

  std::string input;
  while (true) {
    std::getline(std::cin, input);
    monkey_interpreter::Lexer lexer{input};
    for (auto token = lexer.next_token();
         token.type != monkey_interpreter::TokenType::End;
         token = lexer.next_token()) {
      std::cout << std::format("{{Type:{} Literal:{}}}\n",
                               std::to_underlying(token.type), token.literal);
    }
  }
  return 0;
}