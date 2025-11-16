#include "../include/GedcomParser.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

using namespace std;

namespace gedcom {

static inline string trim(const string &s) {
    size_t a = 0;
    while (a < s.size() && isspace((unsigned char)s[a])) ++a;
    size_t b = s.size();
    while (b > a && isspace((unsigned char)s[b-1])) --b;
    return s.substr(a, b-a);
}

// Parse a GEDCOM line like: "0 @I1@ INDI" or "1 NAME John /Doe/"
// Returns tuple: level, xref (maybe empty), tag, value
static tuple<int,string,string,string> parseLine(const string &line) {
    stringstream ss(line);
    string levelStr;
    if (!(ss >> levelStr)) return { -1, "", "", "" };
    int level = -1;
    try { level = stoi(levelStr); } catch(...) { level = -1; }

    string a, b;
    if (!(ss >> a)) return { level, "", "", "" };

    string xref="", tag="", rest="";

    // xref is of form @I1@ and appears as the second token if present
    if (!a.empty() && a.front() == '@' && a.back() == '@') {
        xref = a;
        if (!(ss >> tag)) tag = "";
    } else {
        tag = a;
    }

    // The rest of the line is the value
    getline(ss, rest);
    rest = trim(rest);

    return { level, xref, tag, rest };
}

Parser::Result Parser::parseString(const std::string &content) {
    Result res;
    vector<string> lines;
    {
        string cur;
        stringstream ss(content);
        while (std::getline(ss, cur)) {
            // Normalize CRLF
            if (!cur.empty() && cur.back() == '\r') cur.pop_back();
            lines.push_back(cur);
        }
    }

    // Stack of last node at each level
    vector<shared_ptr<Node>> lastAtLevel;

    shared_ptr<Node> lastNode = nullptr;

    for (size_t i = 0; i < lines.size(); ++i) {
        string ln = lines[i];
        if (trim(ln).empty()) continue;
        auto [level, xref, tag, value] = parseLine(ln);
        if (level < 0) continue; // skip bad lines

        auto node = make_shared<Node>();
        node->level = level;
        node->xref = xref;
        node->tag = tag;
        node->value = value;

        // If this is a continuation line (CONT or CONC), merge to previous node
        if ((tag == "CONT" || tag == "CONC") && lastNode) {
            if (tag == "CONT") {
                if (!lastNode->value.empty()) lastNode->value.push_back('\n');
                lastNode->value += value;
            } else { // CONC
                lastNode->value += value;
            }
            // still keep continuity but don't add a separate node
            continue;
        }

        // Attach node to appropriate parent using level
        if ((size_t)level >= lastAtLevel.size()) {
            // expand vector to hold this level
            lastAtLevel.resize(level+1, nullptr);
        }

        if (level == 0) {
            res.roots.push_back(node);
        } else {
            // find parent at level-1
            if ((size_t)(level-1) < lastAtLevel.size() && lastAtLevel[level-1]) {
                lastAtLevel[level-1]->children.push_back(node);
            } else {
                // no parent found (malformed) => attach as root (tolerant behavior)
                res.roots.push_back(node);
            }
        }

        // store node as last at this level and clear deeper levels
        lastAtLevel[level] = node;
        if ((size_t)level+1 < lastAtLevel.size()) {
            for (size_t j = level+1; j < lastAtLevel.size(); ++j) lastAtLevel[j] = nullptr;
        }

        lastNode = node;
    }

    // Best-effort detection of declared version and charset from HEAD
    // Look for: 0 HEAD ... 1 GEDC 2 VERS X.X.X  OR 1 VERS X.X.X under HEAD
    for (auto &root: res.roots) {
        if (root->tag == "HEAD") {
            // search children
            for (auto &c: root->children) {
                if (c->tag == "GEDC") {
                    for (auto &gc: c->children) {
                        if (gc->tag == "VERS") res.declaredVersion = gc->value;
                    }
                }
                if (c->tag == "CHAR") res.declaredCharset = c->value;
                if (c->tag == "VERS") res.declaredVersion = c->value;
            }
        }
    }

    return res;
}

Parser::Result Parser::parseFile(const std::string &path) {
    ifstream ifs(path, ios::binary);
    Result r;
    if (!ifs) {
        cerr << "Failed to open file: " << path << "\n";
        return r;
    }
    string content;
    {
        stringstream ss;
        ss << ifs.rdbuf();
        content = ss.str();
    }
    return parseString(content);
}

} // namespace gedcom
