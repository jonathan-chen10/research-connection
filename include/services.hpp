#pragma once
#include <string>
#include <vector>
#include "types/author.hpp"

std::vector<Author> collab_path(
  const std::string authorA, const std::string authorB
);
std::string getBody(const std::string url);
