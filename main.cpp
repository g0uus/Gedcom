#include <iostream>
#include <filesystem>
#include "include/GedcomParser.h"
#include "include/GedcomWriter.h"

using namespace std;
using namespace gedcom;
namespace fs = std::filesystem;

static void printNode(const shared_ptr<Node> &n, int indent=0) {
for (int i=0;i<indent;++i) cout << "  ";
cout << n->level << " ";
if (!n->xref.empty()) cout << n->xref << " ";
cout << n->tag;
if (!n->value.empty()) cout << " : '" << n->value << "'";
cout << "\n";
for (auto &c: n->children) printNode(c, indent+1);
}

int main(int argc, char **argv) {
cout << "=== GedcomTest: Parse -> Write -> Re-parse Round-trip Test ===\n\n";

if (argc < 2) {
cout << "Usage: " << argv[0] << " <file.ged>\n";
cout << "Performs a round-trip test: parse file, write to temp, re-parse and compare.\n";
return 1;
}

string inputPath = argv[1];
string tempPath = "/tmp/gedcom_roundtrip.ged";

// --- PARSE original file ---
cout << "[STEP 1] Parsing original file: " << inputPath << "\n";
Parser parser;
auto res1 = parser.parseFile(inputPath);
cout << "  Declared version: " << (res1.declaredVersion.empty()?"(none)":res1.declaredVersion) << "\n";
cout << "  Declared charset: " << (res1.declaredCharset.empty()?"(none)":res1.declaredCharset) << "\n";
cout << "  Top-level nodes: " << res1.roots.size() << "\n";
for (auto &r: res1.roots) printNode(r);
cout << "\n";

// --- WRITE to temp file (GEDCOM 5.5.5) ---
cout << "[STEP 2] Writing parsed tree to temp file (GEDCOM 5.5.5): " << tempPath << "\n";
Writer writer;
Writer::Options opts;
opts.charset = res1.declaredCharset.empty() ? "UTF-8" : res1.declaredCharset;
opts.source = "GedcomTest";
if (!writer.writeFile(tempPath, res1.roots, opts)) {
cerr << "ERROR: Failed to write temp file.\n";
return 1;
}
cout << "  Successfully wrote " << tempPath << "\n\n";

// --- RE-PARSE written file ---
cout << "[STEP 3] Re-parsing written file to verify round-trip:\n";
auto res2 = parser.parseFile(tempPath);
cout << "  Declared version: " << (res2.declaredVersion.empty()?"(none)":res2.declaredVersion) << "\n";
cout << "  Declared charset: " << (res2.declaredCharset.empty()?"(none)":res2.declaredCharset) << "\n";
cout << "  Top-level nodes: " << res2.roots.size() << "\n";
for (auto &r: res2.roots) printNode(r);
cout << "\n";

// --- VERIFY round-trip ---
cout << "[STEP 4] Verification:\n";
if (res1.roots.size() == res2.roots.size()) {
cout << "  ✓ Same number of root nodes (" << res1.roots.size() << ")\n";
} else {
cout << "  ✗ MISMATCH in root node count: " << res1.roots.size() << " vs " << res2.roots.size() << "\n";
}
if (res2.declaredVersion == "5.5.5") {
cout << "  ✓ Re-written file declares GEDCOM 5.5.5\n";
} else {
cout << "  ✗ Re-written file version: " << res2.declaredVersion << "\n";
}
cout << "\n=== Round-trip test complete ===\n";

// Clean up temp
if (fs::exists(tempPath)) {
fs::remove(tempPath);
cout << "Cleaned up temp file.\n";
}

return 0;
}
