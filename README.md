# Connect Groups of Researchers

A C++23 wrapper over the [CSAuthors](https://www.csauthors.net/) API, to query connections between two groups of authors. Useful for people joining a new university, meeting people at a conference, etc.

To avoid excessive API calls, all calls made are cached into a text file `cache.txt` and read/write on each program run. They are also throttled to 1 request per second, so each group cannot be too large.

This was mostly a small project for me to practice C++, but feel free to give it a try and reach out!

LLM Statement: LLMs were used to guide my work and give feedback on my C++, but the code in this project is my own.

## Instructions

This is a CMake project, so build and run as follows:

```
cmake -S . -B build
cmake --build build/
./build/research_connection <file1> <file2>

# to test
./build/research_connection_test
```

Each data file should contain a list of CSAuthors slugs, separated by newlines. I have included [`data/example-src.txt`](./data/example-src.txt) (authors of "Attention Is All You Need") and [`data/example-dst.txt`](./data/example-dst.txt) (authors of "Mastering the game of go without human knowledge") as examples.

Libcurl is the only dependency and must be installed on your system. Tests are done using Catch2. If you do not have it preinstalled, it will fetch from GitHub. If you do not wish to install Catch2 for testing, configure CMake with the flag:

```
cmake -S . -B build -DBUILD_TESTS=OFF
cmake --build build/
```

## Extension Ideas

- Break ties so more collaborations show closer connection
- Display multiple if tie or all of them in order
- Have option to remove author if you don't like top result
- Generate per-name metrics (closest connection for each source name...)
- More than 2 groups?
- Alternative frontend/cache integration
