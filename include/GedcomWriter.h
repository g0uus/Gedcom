#pragma once
#include <string>
#include <memory>
#include "GedcomParser.h"

namespace gedcom {
using namespace std::literals;
class Writer {
public:
    struct Options {
        Options() = default;
        Options(const std::string &cs, const std::string &src, bool ih)
            : charset(cs), source(src), includeHeader(ih) {}    
        std::string charset = "UTF-8";  // CHAR value in HEAD
        std::string source = "GedcomWriter";  // SOUR value in HEAD
        bool includeHeader = true;  // auto-generate HEAD with VERS, CHAR, GEDC
    };

    // Write a tree of nodes to a file in GEDCOM 5.5.5 format
    bool writeFile(const std::string &path, 
                   const std::vector<std::shared_ptr<Node>> &roots,
                   const Options &opts = Options("UTF-8"s, "GedcomWriter"s, true)) ;

    // Write a tree of nodes to a string in GEDCOM 5.5.5 format
    std::string writeString(const std::vector<std::shared_ptr<Node>> &roots,
                            const Options &opts = Options("UTF-8"s, "GedcomWriter"s, true));

private:
    void writeNode(std::string &out, const std::shared_ptr<Node> &node);
};

} // namespace gedcom
