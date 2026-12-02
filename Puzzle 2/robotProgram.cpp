#include "../HelperHeaders/puzzleInput.hpp"
#include "../HelperHeaders/commandLine.hpp"

#include <iostream>
#include <sstream>
#include <unordered_map>

enum INSTRUCTION
{
  R, O, Y, G, B, V, TOTAL
};

INSTRUCTION GetInstruction(const char step)
{
  switch (step)
  {
    case 'r': return R;
    case 'o': return O;
    case 'y': return Y;
    case 'g': return G;
    case 'b': return B;
    case 'v': return V;
    default: return TOTAL;
  }
}

std::string RearrangeProgram(std::string& program)
{
  std::stringstream newProgram;
  std::unordered_map<char, int> instructionFrequency;

  for (int i = 0; i < program.size(); i++)
  {
    instructionFrequency[program[i]]++;
  }
  
  newProgram << std::string(instructionFrequency['r'], 'r');
  newProgram << std::string(instructionFrequency['v'], 'v');
  newProgram << std::string(instructionFrequency['b'], 'b');
  newProgram << std::string(instructionFrequency['g'], 'g');
  newProgram << std::string(instructionFrequency['y'], 'y');
  newProgram << std::string(instructionFrequency['o'], 'o');

  return newProgram.str();
}

int main(int argc, char* argv[])
{
  if (argc < 2) return -1;

  std::string program = ReadPuzzleInput<std::string>(argv[1])[0];
  if (ContainsArgument(argc, argv, "--rearrange")) program = RearrangeProgram(program);
  int totalDistance = 0;
  INSTRUCTION current = R;

  for (int i = 0; i < program.size(); i++)
  {
    INSTRUCTION instruction = GetInstruction(program[i]);
    int stepDistance = instruction - current;
    if (stepDistance < 1) stepDistance = TOTAL - abs(stepDistance);
    totalDistance += stepDistance;
    current = instruction;
  }

  std::cout << "Total Distance travelled: " << totalDistance << "\n";

  return 0;
}