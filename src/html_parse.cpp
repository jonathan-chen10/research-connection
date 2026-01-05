#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>
#include "types/author.hpp"

std::vector<Author> parsePathCSAuthors(std::string_view csAuthorsRes)
{
  std::vector<Author> path;
  std::string::size_type curIdx = 0;
  std::string::size_type nextIdx;
  const std::string prefix = "<a href=\\\"/";
  const std::string sep = "/\\\">";
  std::unordered_set<std::string> seenSlugs;
  while (curIdx < csAuthorsRes.length()){
    nextIdx = csAuthorsRes.find(prefix, curIdx);
    if (nextIdx == std::string::npos) break;
    const std::string::size_type slugStart = nextIdx + prefix.length();
    const std::string::size_type slugEnd = csAuthorsRes.find(sep, slugStart);
    const std::string::size_type nameStart = slugEnd + sep.length();
    const std::string::size_type nameEnd = csAuthorsRes.find("</a>", nameStart);
    const std::string name = std::string(
      csAuthorsRes.substr(nameStart, nameEnd - nameStart)
    );
    const std::string slug = std::string(
      csAuthorsRes.substr(slugStart, slugEnd - slugStart)
    );
    if (!seenSlugs.contains(slug)) {
      const Author nextAuthor{ name, slug };
      path.push_back(nextAuthor);
      seenSlugs.insert(slug);
    }
    curIdx = nameEnd;
  }
  return path;
}
