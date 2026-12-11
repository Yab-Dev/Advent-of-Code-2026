#include "../HelperHeaders/puzzleInput.hpp"
#include "../HelperHeaders/commandLine.hpp"

#include <iostream>
#include <sstream>

std::string ReadInputAfterCharacter(std::string input, char character, int offset)
{
  std::stringstream value;
  int characterIndex = input.find(character);

  for (int i = characterIndex + offset; i < input.size(); i++)
  {
    value << input[i];
  }

  return value.str();
}

int main(int argc, char* argv[])
{
  if (argc < 2) return -1;

  auto puzzleInput = ReadPuzzleInput<std::string>(argv[1]);
  std::string seed = ReadInputAfterCharacter(puzzleInput[0], ':', 2);
  int passStart = std::stoi(ReadInputAfterCharacter(puzzleInput[1], ':', 2));
  int passLength = std::stoi(ReadInputAfterCharacter(puzzleInput[2], ':', 2));

  if (ContainsArgument(argc, argv, "--extPass"))
  {
    constexpr long long passStartExt = 100000000000000;
    passStart += passStartExt;
  }

  std::stringstream passString;
  passString << seed;
  for (int step = 1; passString.str().size() < passStart + passLength; step++)
  {
    for (int i = step * 2 - 2; i > step - 2; i--)
    {
      passString << passString.str()[i];
    }
    std::cout << passString.str().size() / (float)passStart + passLength << "%\n";
  }

  std::stringstream password;
  for (int i = passStart - 1; i < passStart + passLength - 1; i++)
  {
    password << passString.str()[i];
  }

  std::cout << "Password: " << password.str() << '\n';

  return 0;
}