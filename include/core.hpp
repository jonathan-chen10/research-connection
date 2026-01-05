#pragma once
#include <span>
#include <string>
#include <vector>

std::vector<std::string> min_path(
  std::span<const std::string> groupA, 
  std::span<const std::string> groupB
);
