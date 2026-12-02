#pragma once

#ifndef PUZZLEINPUT_H
#define PUZZLEINPUT_H

#include <string>
#include <vector>
#include <fstream>

template <typename T>
inline std::vector<T> ReadPuzzleInput(const std::string& filename) = delete;

template<>
std::vector<std::string> ReadPuzzleInput(const std::string& filename)
{
  std::vector<std::string> lines;
  std::ifstream file(filename);

  if (!file.is_open())
  {
    return lines;
  }

  std::string line;
  while (std::getline(file, line))
  {
    lines.push_back(line);
  }

  return lines;
}

template<>
std::vector<int> ReadPuzzleInput(const std::string& filename)
{
  std::vector<std::string> stringValues = ReadPuzzleInput<std::string>(filename);
  std::vector<int> convertedValues;

  for (int i = 0; i < stringValues.size(); i++)
  {
    convertedValues.push_back(std::stoi(stringValues[i]));
  }

  return convertedValues;
}

#endif