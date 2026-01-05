#pragma once
#include <functional>
#include <string>

struct Author {
  std::string name;
  std::string slug;

  bool operator==(const Author& other) const {
    return slug == other.slug;
  }

  bool operator<(const Author& other) const {
    return slug < other.slug;
  }
};

namespace std {
  template <>
  struct hash<Author> {
      std::size_t operator()(const Author& a) const noexcept {
          return std::hash<std::string>{}(a.slug);
      }
  };
}
