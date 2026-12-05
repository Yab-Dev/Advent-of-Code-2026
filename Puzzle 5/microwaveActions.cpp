#include "microwaveActions.h"

#include <cmath>
#include <string>
#include <sstream>
#include <algorithm>
#include <iostream>

ValueAction::ValueAction(int v)
{
  value = v;
}

int ValueAction::Apply(int input) const
{
  if (input != 0) return (input * 10) + value;

  return value;
}

MultiplyAction::MultiplyAction(int v)
{
  value = v;
}

int MultiplyAction::Apply(int input) const
{
  return input * value;
}

DivideAction::DivideAction(int v)
{
  value = v;
}

int DivideAction::Apply(int input) const
{
  return std::floor((float)input / (float)value);
}

ReplaceAction::ReplaceAction(int a, int b)
{
  removedValue = a;
  replacementValue = b;
}

int ReplaceAction::Apply(int input) const
{
  std::string stringNumber = std::to_string(input);

  std::replace(stringNumber.begin(), stringNumber.end(), '0' + removedValue, '0' + replacementValue);

  return std::stoi(stringNumber);
}

int OctalAction::Apply(int input) const
{
  std::string stringNumber = std::to_string(input);
  std::stringstream octalNumber;

  octalNumber << std::oct << input;

  return std::stoi(octalNumber.str());
}

int BackspaceAction::Apply(int input) const
{
  return input / 10;
}
