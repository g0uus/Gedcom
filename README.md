# GEDCOM parser (5.5.5 with 5.5.1 compatibility)

This small parser reads GEDCOM files into a simple node tree. It's permissive and accepts both GEDCOM 5.5.5 and 5.5.1 header declarations.

Build (requires g++):

```bash
g++ -std=c++17 main.cpp src/GedcomParser.cpp -Iinclude -o gedcom_parser
```

Run:

```bash
./gedcom_parser tests/sample_555.ged
./gedcom_parser tests/sample_551.ged
```

What it returns:
- Prints detected header version and charset (if present).
- Prints a readable tree of nodes (level, optional xref, tag and value).

Notes and next steps:
- This implementation is intentionally tolerant (accepts unknown tags and malformed nesting by attaching to roots).
- For strict validation against the official GEDCOM grammar, add schema checks after parsing.
- Support for encodings beyond reporting `CHAR` is left as future work.
