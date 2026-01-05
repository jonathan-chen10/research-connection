#pragma once
#include <filesystem>
#include <unordered_map>
#include <vector>
#include "types/author.hpp"
#include "types/pair.hpp"

typedef std::unordered_map<OrderedPair<std::string>, std::vector<Author>, OrderedPairHash<std::string>> AuthorMap;

void clearCache(std::filesystem::path path, bool prompt = true);

AuthorMap loadCache(std::filesystem::path path);

void addToCache(std::filesystem::path path, AuthorMap data);
