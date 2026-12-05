#include "../HelperHeaders/puzzleInput.hpp"
#include "../HelperHeaders/commandLine.hpp"
#include "microwaveActions.h"

#include <iostream>
#include <sstream>
#include <unordered_map>
#include <algorithm>

std::vector<MicrowaveAction*>* GetActions(std::string actionsInput)
{
  std::vector<MicrowaveAction*>* actions = new std::vector<MicrowaveAction*>();

  for (int i = 0; i < actionsInput.size(); i++)
  {
    if (actionsInput[i] == '[')
    {
      std::stringstream stream;
      for (int j = i+1; actionsInput[j] != ']'; j++)
      {
        stream << actionsInput[j];
      }

      if (stream.str().find('*') != std::string::npos)
      {
        actions->push_back(new MultiplyAction(stream.str()[1] - '0'));
      }
      else if (stream.str().find('/') != std::string::npos)
      {
        actions->push_back(new DivideAction(stream.str()[1] - '0'));
      }
      else if (stream.str().find('-') != std::string::npos)
      {
        actions->push_back(new ReplaceAction(stream.str()[0] - '0', stream.str()[3] - '0'));
      }
      else if (stream.str().find('o') != std::string::npos)
      {
        actions->push_back(new OctalAction());
      }
      else if (stream.str().find('b') != std::string::npos)
      {
        actions->push_back(new BackspaceAction());
      }
      else
      {
        actions->push_back(new ValueAction(stream.str()[0] - '0'));
      }
    }
  }

  return actions;
}

std::unordered_map<int, int> valuesFound;

void Calculate(std::vector<MicrowaveAction*> actions, int inputValue, int depth)
{
  valuesFound[inputValue]++;  
  if (depth == 3) return;

  for (int i = 0; i < actions.size(); i++)
  {
    int newValue = actions[i]->Apply(inputValue);
    Calculate(actions, newValue, depth + 1);
  }
}

void CalculateAll(std::vector<MicrowaveAction*> actions, int inputValue)
{
  valuesFound[inputValue]++;

  for (int i = 0; i < actions.size(); i++)
  {
    int newValue = actions[i]->Apply(inputValue);
    if (newValue > 9999) return;
    CalculateAll(actions, newValue);
  }
}

int main(int argc, char* argv[])
{
  if (argc < 2) return -1;

  std::string puzzleInput = ReadPuzzleInput<std::string>(argv[1])[0];
  auto microwaveActions = *GetActions(puzzleInput);

  if (ContainsArgument(argc, argv, "--calcall"))
  {
    CalculateAll(microwaveActions, 0);
  }
  else
  {
    Calculate(microwaveActions, 0, 0);
  }

  int totalSum = 0;

  std::vector<std::pair<int, int>> pairs(valuesFound.begin(), valuesFound.end());
  for (int i = 0; i < pairs.size(); i++)
  {
    totalSum += pairs[i].first;
  }

  std::cout << "Sum of all Possible Numbers: " << totalSum;

  return 0;
}