#pragma once
#include <cstddef>
#include <functional>

template <typename T, typename Compare = std::less<T>>
struct OrderedPair
{
  T first;
  T second;

  OrderedPair(const T &a, const T &b, Compare comp = Compare{})
  {
    if (comp(b, a))
    {
      first = b;
      second = a;
    }
    else
    {
      first = a;
      second = b;
    }
  }

  bool operator==(const OrderedPair &other) const
  {
    return first == other.first && second == other.second;
  }
};

template <typename T>
struct OrderedPairHash
{
  std::size_t operator()(const OrderedPair<T> &p) const noexcept
  {
    std::size_t h1 = std::hash<T>{}(p.first);
    std::size_t h2 = std::hash<T>{}(p.second);

    return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
  }
};
