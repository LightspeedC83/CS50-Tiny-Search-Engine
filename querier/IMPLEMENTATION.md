# Main functions for the querier (defined in querier.h) --this excludes main
```C
void query_loop(char *pageDirectory);
void answer_query(char* pageDirectory, char *words[], int num_words);
counters_t* match_query(char *words[], int num_words);
```

# Static helper functions in querier for those main functions to work:
```C
static bool is_blank_line(char *s);
static bool is_all_alpha(char *s);
static int split_words(char *line, char *words[], int max_words);
static bool is_keyword(char* word);
static void find_max(void* arg, const int key, const int count);
static counters_t *intersect_min(counters_t *ctrs1, counters_t *ctrs2);
static void intersect_min_helper(void* arg, const int key, const int count);
static int minimum(int a, int b) ;
static counters_t *union_sum(counters_t *ctrs1, counters_t *ctrs2);
static void union_sum_helper(void* arg, const int key, const int count);
```


The main module of the querier:
- checks it is called with exactly two command-line arguments `pageDirectory indexFilename` (otherwise prints an error to stderr and exits non-zero) 
- validates `pageDirectory` is crawler-produced by confirming it can read `pageDirectory/.crawler` 
- validates it can read `pageDirectory/1` 
- validates `indexFilename` can be opened for reading 
- calls `index_loadIndex(indexFile)` to load the in-memory index data structure 
- calls `query_loop(pageDirectory)` to begin reading and answering queries from stdin until EOF 
- when EOF is reached, calls `index_deleteIndex()` to free the index and exits 0 

The `query_loop(pageDirectory)` function:
- repeatedly reads one line at a time from `stdin` until EOF (`fgets` returns `NULL`) 
- ignores blank/whitespace-only lines using `is_blank_line()` (as required: “ignore blank lines”) 
- checks the line contains only letters and spaces with `is_all_alpha()`; if not, prints an error and skips the query 
- normalizes the line to lowercase using `normalizeWord()` so the query becomes “clean” and case-insensitive 
- tokenizes the normalized line into an array of heap-allocated words using `split_words()` (splitting on whitespace) 
- validates query syntax according to the rules: operators (`and`, `or`) cannot be first/last and cannot be adjacent; on syntax error prints an error message and does not run the query 
- prints a “clean query” representation for the user before executing the search 
- if the query is syntactically valid, calls `answer_query(pageDirectory, words, num_words_allocated)`
- frees every allocated `words[i]` after processing the query (whether it matched anything or not)

The `answer_query(pageDirectory, words, num_words)` function:
- calls `match_query(words, num_words)` to compute a `counters_t*` mapping `docID -> score` for all documents satisfying the query 
- ranks and prints results in decreasing score order using the recommended “selection sort” pattern:
  - uses `counters_iterate(..., find_max)` to find the current max-scoring `(docID, score)` pair 
  - prints `No documents match.` if the max score is 0 on the first iteration (meaning nothing satisfied the query) 
  - otherwise prints the score, docID, and URL for that document (URL is obtained by reading the document file in `pageDirectory`, via `pagedir_load` + `webpage_getURL`) 
  - sets that doc’s score to 0 with `counters_set(results, best_docID, 0)` and repeats to find the next-best document 
- deletes the results counters at the end (`counters_delete(results)`)

The `match_query(words, num_words)` function (core query evaluation):
- implements the required precedence: query is an OR of AND-sequences (“and” binds tighter than “or”) 
- maintains two working counters structures while scanning the tokens:
  - a “running product” (`running_product`) for the current AND-sequence, built by intersecting word counters and using the minimum counts as scores 
  - a “running sum” (`sum`) for the overall query, built by unioning completed AND-sequences and summing their scores per document 
- ignores explicit `"and"` tokens (since AND is implicit between adjacent words) 
- on `"or"`, it “finalizes” the current AND-sequence by unioning its running product into the running sum, then resets the running product for the next sequence 
- returns the final `sum` counters: the set of satisfying documents with their final scores 

The counters-combination helpers (`intersect_min`, `union_sum`):
- `intersect_min(ctrs1, ctrs2)` builds a new counters representing the intersection of two word-result sets; for each shared docID it stores `min(count1, count2)` to match AND scoring 
- `union_sum(ctrs1, ctrs2)` builds a new counters representing the union of two sets; for each docID it stores `count1 + count2` (treating missing as 0) to match OR scoring 
- both rely on `counters_iterate`, `counters_get`, and `counters_set`, as recommended, without needing to modify the counters module 

