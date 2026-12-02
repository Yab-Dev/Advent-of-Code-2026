#include "../HelperHeaders/puzzleInput.hpp"

#include <iostream>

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

int main(int argc, char* argv[])
{
  if (argc != 2) return -1;

  std::string program = ReadPuzzleInput<std::string>(argv[1])[0];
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