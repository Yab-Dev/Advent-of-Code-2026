#include "../HelperHeaders/puzzleInput.hpp"

#include <unordered_map>
#include <algorithm>
#include <iostream>


int main(int argc, char* argv[])
{
  if (argc != 2) return -1;

  auto values = ReadPuzzleInput<int>(argv[1]);

  std::unordered_map<int, int> counts;
  for (int i = 0; i < values.size(); i++)
  {
    counts[values[i]]++;
  }

  // Move the map values into a vector so it can be sorted
  std::vector<std::pair<int, int>> pairs(counts.begin(), counts.end());

  // Sort the vector based on their frequencies
  std::sort(pairs.begin(), pairs.end(), [](const auto& a, const auto& b) { return a.second > b.second; });

  std::cout << "Top 3 values in order:\n";
  int multipliedTopValues = 1;
  for (int i = 0; i < 3; i++)
  {
    std::cout << pairs[i].first << ": " << pairs[i].second << "\n";
    multipliedTopValues *= pairs[i].first;
  }
  std::cout << "Top 3 values multiplied: " << multipliedTopValues << "\n\n";

  std::cout << "Bottom 3 values in order:\n";
  int multipliedBotValues = 1;
  for (int i = 0; i < 3; i++)
  {
    int index = pairs.size() - i - 1;
    std::cout << pairs[index].first << ": " << pairs[index].second << "\n";
    multipliedBotValues *= pairs[index].first;
  }
  std::cout << "Bottom 3 values multiplied: " << multipliedBotValues << "\n\n";

  return 0;
}