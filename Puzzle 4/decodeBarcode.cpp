#include "../HelperHeaders/puzzleInput.hpp"
#include "../HelperHeaders/commandLine.hpp"

#include <iostream>
#include <sstream>

int DecodeBarcode(const std::string& barcode)
{
  for (int patternSize = 1; patternSize < barcode.size(); patternSize++)
  {
    std::vector<char> pattern(patternSize, ' ');
    bool fail = false;
    for (int i = 0; i < barcode.size(); i++)
    {
      int patternPosition = i % patternSize;
      if (barcode[i] == '?') continue;
      else if (pattern[patternPosition] == ' ') 
      {
        pattern[patternPosition] = barcode[i];
        continue;
      }
      else if (pattern[patternPosition] != barcode[i]) 
      {
        fail = true;
        break;
      }
    }
    if (!fail) return patternSize;
  }

  return barcode.size();
}

int main(int argc, char* argv[])
{
  if (argc < 2) return -1;

  auto barcodes = ReadPuzzleInput<std::string>(argv[1]);
  int totalInstructions = 0;

  if (ContainsArgument(argc, argv, "--combine"))
  {
    std::stringstream combinedBarcodes;

    for (int i = 0; i < barcodes.size(); i++)
    {
      combinedBarcodes << barcodes[i];
    }

    totalInstructions = DecodeBarcode(combinedBarcodes.str());
  }
  else
  {
    for (int i = 0; i < barcodes.size(); i++)
    {
      totalInstructions += DecodeBarcode(barcodes[i]);
    }
  }

  std::cout << "Minumum Number of Instructions: " << totalInstructions << "\n";

  return 0;
}