#include <iostream>
#include "include/GedcomParser.h"

using namespace std;
using namespace gedcom;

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
	cout << "GEDCOM parser test (accepts 5.5.5 and 5.5.1)\n";

	if (argc < 2) {
		cout << "Usage: " << argv[0] << " <file.ged>\n";
		cout << "Or run with sample files in tests/ to try both sample files." << endl;
		return 1;
	}

	Parser p;
	auto res = p.parseFile(argv[1]);
	cout << "Declared version: " << (res.declaredVersion.empty()?"(none)":res.declaredVersion) << "\n";
	cout << "Declared charset: " << (res.declaredCharset.empty()?"(none)":res.declaredCharset) << "\n";
	cout << "Top-level nodes: " << res.roots.size() << "\n";
	for (auto &r: res.roots) printNode(r);

	return 0;
}
//
//
//
