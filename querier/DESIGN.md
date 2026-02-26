# CS 50 | Lab

## CS 50: Software Design and Implementation (Winter 2026)

# Lab 6: TSE Querier

## Requirements Spec

The TSE Querier is a standalone program that reads the index file produced by the TSE Indexer, and page files produced by the TSE Querier, and answers search queries submitted via stdin. [1]

### The querier shall

- execute from a command line with usage syntax  
  `./querier pageDirectory indexFilename` [1]  
  where `pageDirectory` is the pathname of a directory produced by the Crawler, and  
  where `indexFilename` is the pathname of a file produced by the Indexer. [1]

- validate it received exactly two command-line arguments and that [1]
  - `pageDirectory` is the pathname for a directory produced by the Crawler, and [1]
  - `indexFilename` is the pathname of a file that can be read; [1]

- load the index from `indexFilename` into an internal data structure. [1]

- read search queries from stdin, one per line, until EOF. [1]

- clean and parse each query according to the syntax described below. [1]

- if the query syntax is somehow invalid, print an error message, do not perform the query, and prompt for the next query. [1]

- print the 'clean' query for user to see. [1]

- use the index to identify the set of documents that satisfy the query, as described below. [1]

- if the query is empty (no words), print nothing. [1]

- if no documents satisfy the query, print `No documents match.` [1]

- otherwise, rank the resulting set of documents according to its score, as described below, and print the set of documents in decreasing rank order; for each, list the score, document ID and URL. [1]  
  (Obtain the URL by reading the first line of the relevant document file from the `pageDirectory`.) [1]

- output nothing to stdout other than what is indicated above [1]

- exit zero when EOF is reached on stdin; exit with an error message to stderr and non-zero exit status on encountering an unrecoverable error, including [1]
  - out of memory, [1]
  - invalid command-line arguments, [1]
  - unable to read a file named `pageDirectory/.crawler`, [1]
  - unable to read a file named `pageDirectory/1` [1]
  - unable to read a file named `indexFilename` [1]

### The querier may assume that

- `pageDirectory` has files named `1`, `2`, `3`, ..., without gaps. [1]
- The content of files in `pageDirectory` follow the format as defined in the specs; thus your code (to read the files) need not have extensive error checking. [1]
- The content of the file named by `indexFilename` follows our index file format (as defined in Lab 5); thus your code (to recreate an index structure by reading a file) need not have extensive error checking. [1]
- The provided index file corresponds to the provided `pageDirectory`, that is, was built by indexer from the files in that directory. [1]

---

## Queries

The specs above indicate that you read one query per line, parse the query according to its syntax, determine which documents satisfy the query, and determine score for each document satisfying the query. [1]

### Syntax

A query is a sequence of words, with optional boolean operators (`and`, `or`), where `and` has higher precedence than `or`. [1]

- A space is any character for which `isspace()` returns true. [1]
- Spaces is a sequence of one or more space characters. [1]

Processing rules: [1]
1. Ignore blank lines (i.e., empty or nothing but spaces). [1]
2. Translate all upper-case letters on the input line into lower-case. [1]
3. Parse using the syntax below. [1]

Backus-Naur Form (BNF): [1]

- `query       ::= <andsequence> [or <andsequence>]...` [1]
- `andsequence ::= <word> [ [and] <word>]...` [1]

Where `word` is a sequence of one or more (lower-case) letters; words are separated by spaces. [1]

Notes: [1]
- The literal `and` may be left out and is thus implicit. [1]
- `and` has higher precedence (binds more tightly) than `or`. [1]

Examples: [1]

Single-word examples (all equivalent): [1]
- `Dartmouth`
- `dartmouth`
- `dartmouth`

Two-word examples (all equivalent): [1]
- `Dartmouth College`
- `dartmouth college`
- `dartmouth and college`
- `dartmouth    AND    College`

The following two examples are different: [1]
- `Dartmouth College AND computer science`
- `Dartmouth College or computer science`

Some queries with syntax errors include: [1]
- `and`
- `or`
- `and earth`
- `or earth`
- `planet earth or`
- `planet earth and`
- `planet earth and or science`
- `planet earth and and science`
- `planet earth or and science`

Reasons include: [1]
- `and` / `or` cannot appear at the beginning or end of a query [1]
- `and` and `or` cannot be adjacent [1]
- characters other than letters or spaces are disallowed [1]

Example error outputs: [1]
- `Error: 'and' cannot be first`
- `Error: 'or' cannot be first`
- `Error: 'or' cannot be last`
- `Error: 'and' cannot be last`
- `Error: 'and' and 'or' cannot be adjacent`
- `Error: bad character '!' in query.`
- `Error: bad character '(' in query.`

---

## Satisfy

- A document satisfies a single-word query for `word` if the index indicates that `word` appears in that document. [1]
- A document satisfies a conjunction (aka andsequence) `wordA and wordB` if the index indicates that both `wordA` and `wordB` appear in the document. [1]
- A document satisfies a disjunction `wordA or wordB` if the index indicates that either `wordA` and `wordB` appear in the document. [1]

Note: 1-letter and 2-letter words never appear in the index, given the specs for the Indexer; thus no documents satisfy a single-word query if that word has fewer than 3 letters. [1]

---

## Score

- The score for a document satisfying a single-word query for `word` is the number of occurrences of `word` in that document. [1]
- The score for a document satisfying a conjunction (aka andsequence) `wordA and wordB` is the minimum of the score for `wordA` and the score for `wordB` on this document. [1]
- The score for a document satisfying a disjunction `wordA or wordB` is the sum of the score for `wordA` and the score for `wordB` on this document (even if `wordA == wordB`). [1]