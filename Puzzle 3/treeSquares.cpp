#include "../HelperHeaders/puzzleInput.hpp"

#include <iostream>

int main(int argc, char* argv[])
{
  if (argc < 2) return -1;

  auto treeGrid = ReadPuzzleInput<std::string>(argv[1]);
  int squaresFound = 0;

  for (int y = 0; y < treeGrid.size(); y++)
  {
    for (int x = 0; x < treeGrid[y].size(); x++)
    {
      if (treeGrid[y][x] != '#') continue;

      for (int i = x + 1; i < treeGrid[y].size(); i++)
      {
        if (treeGrid[y][i] != '#') continue;

        int squareY = y + i - x;
        if (squareY >= treeGrid.size()) continue;
        if (treeGrid[squareY][x] != '#') continue;
        if (treeGrid[squareY][i] != '#') continue;

        squaresFound++;
      }
    }
  }

  std::cout << "Total Squares Found: " << squaresFound << "\n";

  return 0;
}