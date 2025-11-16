#pragma once
#include <string>
#include <vector>
#include <memory>

namespace gedcom {

struct Node {
    int level = 0;
    std::string xref; // optional @I1@
    std::string tag;  // e.g., NAME, BIRT, INDIVIDUAL
    std::string value; // rest of the line
    std::vector<std::shared_ptr<Node>> children;
};

class Parser {
public:
    struct Result {
        std::vector<std::shared_ptr<Node>> roots;
        std::string declaredVersion; // e.g. "5.5.5" or "5.5.1" if present
        std::string declaredCharset; // e.g. "UTF-8" or "ANSEL"
    };

    // Parse a whole file at path. Returns a tree of nodes and header info.
    Result parseFile(const std::string &path);

    // Parse GEDCOM content from a string (useful for tests)
    Result parseString(const std::string &content);
};

} // namespace gedcom
