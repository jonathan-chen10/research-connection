#pragma once
#include <string>
#include <vector>
#include "types/author.hpp"

std::vector<Author> parsePathCSAuthors(std::string_view csAuthorsRes);
