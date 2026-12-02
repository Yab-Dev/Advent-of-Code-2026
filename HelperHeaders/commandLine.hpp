#pragma once

#ifndef COMMANDLINE_H
#define COMMANDLINE_H

#include <string>

bool ContainsArgument(int argc, char* argv[], const std::string& argument)
{
  for (int i = 0; i < argc; i++)
  {
    if (argv[i] == argument) return true;
  }
  return false;
}

#endif