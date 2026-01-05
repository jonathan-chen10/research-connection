#include <catch2/catch_test_macros.hpp>
#include <filesystem>
#include <string>
#include <vector>
#include "types/author.hpp"
#include "types/pair.hpp"
#include "cache.hpp"

#include <iostream>

TEST_CASE("Cache successfully loads saved file", "[cache]")
{
    std::filesystem::path tmp = "tmp_cache.txt";
    AuthorMap data;
    Author author1 = Author{"A", "a"};
    Author author2 = Author{"M", "m"};
    Author author3 = Author{"B", "b"};
    data[OrderedPair<std::string>("a", "b")] = {author1, author2, author3};

    addToCache(tmp, data);
    auto loaded = loadCache(tmp);

    REQUIRE(loaded.size() == 1);
    REQUIRE(loaded.at(OrderedPair<std::string>("a", "b")).size() == 3);
    REQUIRE(loaded.at(OrderedPair<std::string>("a", "b")) == std::vector{author1, author2, author3});
    REQUIRE(loaded.at(OrderedPair<std::string>("b", "a")).size() == 3);
    REQUIRE(loaded.at(OrderedPair<std::string>("b", "a")) == std::vector{author1, author2, author3});
    std::filesystem::remove(tmp);
}

TEST_CASE("Cache successfully updates new changes", "[cache]")
{
    std::filesystem::path tmp = "tmp_cache.txt";
    AuthorMap data;
    Author author1 = Author{"A", "a"};
    Author author2 = Author{"M", "m"};
    Author author3 = Author{"B", "b"};
    Author author4 = Author{"C", "c"};
    data[OrderedPair<std::string>("a", "b")] = {author1, author2, author3};

    addToCache(tmp, data);
    auto loaded = loadCache(tmp);

    REQUIRE(loaded.size() == 1);
    REQUIRE(loaded.at(OrderedPair<std::string>("a", "b")).size() == 3);
    loaded[OrderedPair<std::string>("b", "c")] = {author3, author2, author1, author4};
    addToCache(tmp, loaded);

    auto loaded2 = loadCache(tmp);
    REQUIRE(loaded2.size() == 2);
    REQUIRE(loaded2.at(OrderedPair<std::string>("a", "b")).size() == 3);
    REQUIRE(loaded2.at(OrderedPair<std::string>("c", "b")).size() == 4);

    std::filesystem::remove(tmp);
}

TEST_CASE("Cache fails when cleared", "[cache]")
{
    std::filesystem::path tmp = "tmp_cache.txt";
    AuthorMap data;
    Author author1 = Author{"A", "a"};
    Author author2 = Author{"M", "m"};
    Author author3 = Author{"B", "b"};
    data[OrderedPair<std::string>("a", "b")] = {author1, author2, author3};

    addToCache(tmp, data);
    auto loaded = loadCache(tmp);

    REQUIRE(loaded.size() == 1);
    REQUIRE(loaded.at(OrderedPair<std::string>("a", "b")).size() == 3);

    clearCache(tmp, false);
    loaded = loadCache(tmp);
    for(auto kv : loaded) {
        std::cout << kv.first.first << "," << kv.first.second << std::endl; 
    } 
    REQUIRE(loaded.size() == 0);

    std::filesystem::remove(tmp);
}
