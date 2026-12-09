#include "../HelperHeaders/puzzleInput.hpp"

#include <iostream>
#include <unordered_map>
#include <sstream>
#include <numeric>

std::string GetLocationFromInstruction(std::string instruction)
{
  std::stringstream location;
  for (int i = 0; instruction[i] != ' '; i++)
  {
    location << instruction[i];
  }
  return location.str();
}

std::unordered_map<std::string, int> GetLocationIndexes(std::vector<std::string> instructions)
{
  std::unordered_map<std::string, int> locationIndexes;

  for (int i = 0; i < instructions.size(); i++)
  {
    std::string location = GetLocationFromInstruction(instructions[i]);
    locationIndexes[location] = i;
  }

  return locationIndexes;
}

struct BetweenInstruction
{
  std::string firstLocation;
  std::string secondLocation;
};
BetweenInstruction ParseBetweenInstruction(std::string& instruction, int locationNameLength)
{
  constexpr int isBetweenBufferLength = sizeof("is between ");
  constexpr int andBufferLength = sizeof("and ");

  BetweenInstruction betweenInstruction;

  std::stringstream firstLocation;
  std::stringstream secondLocation;

  int i = locationNameLength + isBetweenBufferLength;
  for (i; instruction[i] != ' '; i++)
  {
    firstLocation << instruction[i];
  }
  betweenInstruction.firstLocation = firstLocation.str();

  for (i = i + andBufferLength; i < instruction.size(); i++)
  {
    secondLocation << instruction[i];
  }
  betweenInstruction.secondLocation = secondLocation.str();

  return betweenInstruction;
}

struct TransformationInstruction
{
  std::string initialLocation;
  std::pair<int, int> transformation;
};
TransformationInstruction ParseTransformationInstruction(std::string& instruction, int locationNameLength)
{
  constexpr int isBufferLength = sizeof("is");
  constexpr int fromBufferLength = sizeof("from ");

  TransformationInstruction transformationInstruction;

  std::stringstream xTransformation;
  std::stringstream yTransformation;
  std::stringstream initialLocation;

  int i = locationNameLength + isBufferLength;
  for (i; instruction[i] != ','; i++)
  {
    xTransformation << instruction[i];
  }
  transformationInstruction.transformation.first = std::stoi(xTransformation.str());

  for (i = i + 1; instruction[i] != ' '; i++)
  {
    yTransformation << instruction[i];
  }
  transformationInstruction.transformation.second = std::stoi(yTransformation.str());

  for (i = i + fromBufferLength; i < instruction.size(); i++)
  {
    initialLocation << instruction[i];
  }
  transformationInstruction.initialLocation = initialLocation.str();

  return transformationInstruction;
}

std::pair<int, int> ParseCoordinateInstruction(std::string& instruction, int locationNameLength)
{
  constexpr int isAtBufferLength = sizeof("is at");

  std::pair<int, int> coordinates;

  std::stringstream xCoord;
  std::stringstream yCoord;

  int i = locationNameLength + isAtBufferLength;
  for (i; instruction[i] != ','; i++)
  {
    xCoord << instruction[i];
  }
  coordinates.first = std::stoi(xCoord.str());

  for (i = i + 1; i < instruction.size(); i++)
  {
    yCoord << instruction[i];
  }
  coordinates.second = std::stoi(yCoord.str());

  return coordinates;
}

std::pair<int, int> GetLocationCoordinates(const std::string &locationName, 
  std::vector<std::string>& instructions, std::unordered_map<std::string, int>& indexes, std::unordered_map<std::string, std::pair<int, int>>& knownLocations)
{
  if (knownLocations.count(locationName))
  {
    return knownLocations[locationName];
  }

  std::string instruction = instructions[indexes[locationName]];
  if (instruction.find("between") != std::string::npos)
  {
    // Between instruction found
    auto betweenInstruction = ParseBetweenInstruction(instruction, locationName.size());
    std::pair<int, int> firstLocationCoordinates = GetLocationCoordinates(betweenInstruction.firstLocation, instructions, indexes, knownLocations);
    std::pair<int, int> secondLocationCoordinates = GetLocationCoordinates(betweenInstruction.secondLocation, instructions, indexes, knownLocations);

    std::pair<int, int> coordinates;
    coordinates.first = firstLocationCoordinates.first + (secondLocationCoordinates.first - firstLocationCoordinates.first) / 2;
    coordinates.second = firstLocationCoordinates.second + (secondLocationCoordinates.second - firstLocationCoordinates.second) / 2;

    knownLocations[locationName] = coordinates;
    return coordinates;
  }
  else if (instruction.find("+") != std::string::npos || instruction.find("-") != std::string::npos)
  {
    // Transformation instruction found
    auto transformationInstruction = ParseTransformationInstruction(instruction, locationName.size());
    std::pair<int, int> coordinates = GetLocationCoordinates(transformationInstruction.initialLocation, instructions, indexes, knownLocations);
    coordinates.first += transformationInstruction.transformation.first;
    coordinates.second += transformationInstruction.transformation.second;

    knownLocations[locationName] = coordinates;
    return coordinates;
  } 
  else
  {
    // Coordinate instruction found
    auto coordinates = ParseCoordinateInstruction(instruction, locationName.size());
    knownLocations[locationName] = coordinates;
    return coordinates;
  }
}

int main(int argc, char* argv[])
{
  if (argc < 2) return -1;

  auto instructions = ReadPuzzleInput<std::string>(argv[1]);
  std::unordered_map<std::string, int> locationIndexes = GetLocationIndexes(instructions);
  std::unordered_map<std::string, std::pair<int, int>> knownLocations;

  std::pair<int, int> shovelLocation = GetLocationCoordinates("SHOVEL", instructions, locationIndexes, knownLocations);

  std::cout << "Shovel Location: " << shovelLocation.first << ", " << shovelLocation.second << "\n";

  return 0;
}