#include <fstream>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>
#include "core.hpp"

std::vector<std::string> readLines(const std::string path) {
  std::ifstream file(path);
  if (!file) {
    throw std::runtime_error("Failed to open file: " + path);
  }

  std::vector<std::string> lines;
  std::string line;
  while (std::getline(file, line)) {
      lines.push_back(line);
  }
  return lines;
}

int main(int argc, char** argv) {
  if (argc != 3) {
    std::cerr << "Run: " << argv[0] << " <group1_path> <group2_path>"  << std::endl;
    return 1;
  }

  std::vector<std::string> groupA, groupB;
  try {
    groupA = readLines(argv[1]);
    groupB = readLines(argv[2]);
    std::vector<std::string> path = min_path(groupA, groupB);
    std::cout << "Shortest path requires " << path.size() - 1 << " hops:" 
    << std::endl << std::accumulate(
      path.begin() + 1, path.end(), path[0], 
      [](std::string a, std::string s){ return a + " <--> " + s; }
    ) << std::endl;
  }
  catch (const std::runtime_error& e) { 
    std::cerr << e.what() << std::endl;
    return 1;
  } 
}
