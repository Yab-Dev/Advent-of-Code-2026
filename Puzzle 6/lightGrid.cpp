#include "../HelperHeaders/puzzleInput.hpp"

#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <sstream>
#include <algorithm>
#include <queue>

std::unordered_map<int, std::unordered_set<int>> GetGrid(std::vector<std::string> input)
{
  std::unordered_map<int, std::unordered_set<int>> grid;

  for (int i = 0; i < input.size(); i++)
  {
    std::stringstream firstNumberStream;
    int charIndex = 0;
    for (charIndex = 0; input[i][charIndex] != '-'; charIndex++)
    {
      firstNumberStream << input[i][charIndex];
    }
    int firstNumber = std::stoi(firstNumberStream.str());
    charIndex++;

    while (charIndex <= input[i].size())
    {
      std::stringstream secondNumberStream;
      for (charIndex; input[i][charIndex] != ',' && charIndex < input[i].size(); charIndex++)
      {
        secondNumberStream << input[i][charIndex];
      }
      int secondNumber = std::stoi(secondNumberStream.str());
      charIndex++;

      grid[firstNumber].insert(secondNumber);
      grid[secondNumber].insert(firstNumber);
    }
  }

  return grid;
}

int main(int argc, char* argv[])
{
  if (argc < 2) return -1;

  auto tangledLights = ReadPuzzleInput<std::string>(argv[1]);
  auto grid = GetGrid(tangledLights);

  std::vector<std::pair<int, std::unordered_set<int>>> pairs(grid.begin(), grid.end());

  std::sort(pairs.begin(), pairs.end(), [](const auto& a, const auto& b) { return a.second.size() < b.second.size(); });

  std::vector<int> cornerTiles;
  std::cout << "CORNERS: \n";
  for (int i = 0; i < 4; i++)
  {
    std::cout << pairs[i].first << ": ";
    std::cout << pairs[i].second.size();
    std::cout << '\n';

    cornerTiles.push_back(pairs[i].first);
  }

  std::vector<std::unordered_map<int, int>> distanceToCorner;
  std::unordered_set<int> centerCanidates;

  for (int i = 0; i < cornerTiles.size(); i++)
  {
    std::unordered_set<int> visitedTiles;
    std::queue<int> tilesToVisit;
    distanceToCorner.push_back(std::unordered_map<int, int>());

    tilesToVisit.push(cornerTiles[i]);
    visitedTiles.emplace(cornerTiles[i]);
    distanceToCorner[i][cornerTiles[i]] = 0;

    while (tilesToVisit.size() > 0)
    {
      int tile = tilesToVisit.front();
      tilesToVisit.pop();

      for (const auto& neighbor : grid[tile])
      {
        if (visitedTiles.find(neighbor) == visitedTiles.end())
        {
          visitedTiles.emplace(neighbor);
          tilesToVisit.push(neighbor);
          distanceToCorner[i][neighbor] = distanceToCorner[i][tile] + 1;


        }
      }
    }
  }

  for (int i = 0; i < pairs.size(); i++)
  {
    int tile = pairs[i].first;

    bool equal = true;
    for (int j = 1; j < distanceToCorner.size(); j++)
    {
      if (distanceToCorner[j][tile] != distanceToCorner[j-1][tile])
      {
        equal = false;
        break;
      }
    }
    if (equal)
    {
      std::cout << "Center Light: " << tile;
    }
  }
}