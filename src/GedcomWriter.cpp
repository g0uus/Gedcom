#include "../include/GedcomWriter.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <ctime>

using namespace std;

namespace gedcom {

void Writer::writeNode(std::string &out, const std::shared_ptr<Node> &node) {
    // Write: LEVEL XREF TAG VALUE
    out += to_string(node->level);
    out += " ";
    if (!node->xref.empty()) {
        out += node->xref + " ";
    }
    out += node->tag;
    if (!node->value.empty()) {
        out += " " + node->value;
    }
    out += "\n";

    // Recursively write children
    for (const auto &child : node->children) {
        writeNode(out, child);
    }
}

std::string Writer::writeString(const std::vector<std::shared_ptr<Node>> &roots,
                                 const Options &opts) {
    string out;

    // Auto-generate HEAD if requested and not present
    if (opts.includeHeader && 
        (roots.empty() || roots[0]->tag != "HEAD")) {
        out += "0 HEAD\n";
        out += "1 SOUR " + opts.source + "\n";
        out += "1 GEDC\n";
        out += "2 VERS 5.5.5\n";
        out += "1 CHAR " + opts.charset + "\n";
    }

    // Write all root nodes (if HEAD was auto-generated, user roots follow)
    for (const auto &root : roots) {
        writeNode(out, root);
    }

    // Append trailer if not present
    if (roots.empty() || roots.back()->tag != "TRLR") {
        out += "0 TRLR\n";
    }

    return out;
}

bool Writer::writeFile(const std::string &path,
                       const std::vector<std::shared_ptr<Node>> &roots,
                       const Options &opts) {
    string content = writeString(roots, opts);
    ofstream ofs(path, ios::binary);
    if (!ofs) {
        cerr << "Failed to open file for writing: " << path << "\n";
        return false;
    }
    ofs << content;
    ofs.close();
    return true;
}

} // namespace gedcom
