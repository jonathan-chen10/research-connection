#include <cstddef>
#include <filesystem>
#include <fstream>
#include <ios>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>
#include "types/author.hpp"
#include "types/pair.hpp"
#include "cache.hpp"

bool promptClear()
{
  std::string ans;
  std::cout << "Are you sure you want to clear cache? Type \"yes\" to continue.";
  std::getline(std::cin, ans);
  return (ans == "yes" || ans == "YES" || ans == "Yes");
}

void clearCache(std::filesystem::path path, bool prompt)
{
  if (!prompt || promptClear())
  {
    std::ofstream wfile(path, std::ios::trunc);
    if (!wfile)
    {
      std::cerr << "Cache file " << path << "does not exist";
    }
    wfile << std::endl;
  }
}

AuthorMap loadCache(std::filesystem::path path)
{
  std::ifstream file(path);
  if (!file)
  {
    throw std::runtime_error("Failed to open cache file " + path.string());
  }
  AuthorMap res;

  std::string line;
  while (std::getline(file, line)) {
    if (line.find("\t") == std::string::npos) continue;
    std::vector<Author> curPath;
    std::vector<std::string> buf;
    std::string::size_type idx = 0;
    std::string::size_type nextIdx;
    int fieldIdx = 0;
    while (idx < line.length()) {
      nextIdx = line.find("\t", idx + 1);
      if (nextIdx == std::string::npos) nextIdx = line.length();
      buf.push_back(line.substr(idx, nextIdx - idx));
      idx = nextIdx + 1;
      fieldIdx++;
      if (fieldIdx == 2) {
        curPath.push_back(Author{ buf[0], buf[1] });
        fieldIdx = 0;
        buf.clear();
      }
    }
    res[OrderedPair<std::string>{ curPath[0].slug, curPath[curPath.size() - 1].slug }] = curPath;
  }
  return res;
}

void addToCache(std::filesystem::path path, AuthorMap data) {
  AuthorMap oldCache;
  try {
    oldCache = loadCache(path);
  } catch (const std::runtime_error& e) {
    oldCache = {};
  }
  AuthorMap newCache = data;
  newCache.insert(oldCache.begin(), oldCache.end());

  std::ofstream wfile(path, std::ios::trunc);
  if (!wfile)
  {
    std::cerr << "Error writing to cache file " << path;
  }

  for (const auto & [ key, value ] : newCache) {
    for (const Author a : value) {
      wfile << a.name << "\t" << a.slug << "\t";
    }
    wfile << std::endl;
  }
}
