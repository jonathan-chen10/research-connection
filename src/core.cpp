#include <algorithm>
#include <format>
#include <iostream>
#include <stdexcept>
#include <span>
#include <string>
#include <vector>
#include "types/author.hpp"
#include "types/pair.hpp"
#include "cache.hpp"
#include "services.hpp"

auto CACHE_PATH = "cache.txt";

std::vector<std::string> min_path(
  std::span<const std::string> groupA, 
  std::span<const std::string> groupB
) {
  if (groupA.size() == 0) {
    throw std::runtime_error("Source file is empty!");
  }
  if (groupB.size() == 0) {
    throw std::runtime_error("Destination file is empty!");
  }

  AuthorMap cache;
  try {
    cache = loadCache(CACHE_PATH);
  } catch (const std::runtime_error& e) {
    cache = {};
  }

  std::vector<std::string> bestPath;
  int bestSize = 256;
  int counter = 0;
  int numCombos = groupA.size() * groupB.size();
  for (std::string researcherA : groupA) {
    for (std::string researcherB : groupB) {
      counter++;
      std::cout << counter << "/" << numCombos << ": " << researcherA << " to " 
      << researcherB << std::endl;

      OrderedPair<std::string> pair{ researcherA, researcherB };
      std::vector<Author> candidatePath;
      if (cache.contains(pair)) {
        candidatePath = cache[pair];
      } else {
        candidatePath = collab_path(researcherA, researcherB);
        cache[pair] = candidatePath;
      }
      //std::cout << candidatePath.size() << std::endl;
      if (candidatePath.size() == 0) {
        throw std::runtime_error(
          std::format("Zero-length path found between {} and {}", 
            researcherA, researcherB));
      }
      if (candidatePath.size() < bestSize) {
        std::vector<std::string> path(candidatePath.size());
        std::transform(
          candidatePath.begin(), candidatePath.end(), path.begin(), 
          [](Author a){ return a.name; }
        );
        bestPath = path;
        bestSize = path.size();
      }
      if (bestSize == 1) return bestPath;
    }
  }

  addToCache(CACHE_PATH, cache);

  return bestPath;
}
