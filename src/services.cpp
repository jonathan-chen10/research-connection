#include <chrono>
#include <cstddef>
#include <curl/curl.h>
#include <curl/easy.h>
#include <format>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>
#include "types/author.hpp"
#include "html_parse.hpp"

size_t writeCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
  std::string *response = (std::string *)userp;
  response->append((char *)contents, nmemb);
  return nmemb;
}

std::string getBody(const std::string url)
{
  CURL *curl = curl_easy_init();
  if (curl)
  {
    CURLcode result;
    std::string responseText;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPGET, 1);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&responseText);
    result = curl_easy_perform(curl);
    if (result != CURLE_OK)
    {
      throw std::runtime_error("GET failed for input " + url);
    }
    curl_easy_cleanup(curl);
    // throttle
    std::this_thread::sleep_for(std::chrono::seconds(1));
    return responseText;
  }
  else
  {
    throw std::runtime_error("Failed to instantiate curl");
  }
}

std::vector<Author> collab_path(
    const std::string authorA, const std::string authorB)
{
  const std::string url = std::format(
      "https://www.csauthors.net/services/path/{}/{}", authorA, authorB);

  const std::string res = getBody(url);
  return parsePathCSAuthors(res);
}
