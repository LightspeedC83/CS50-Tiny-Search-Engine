# Build and Run Querier
Build querier with 
```bash
make querier
```

Run querier with 
```bash
./querier pageDirectory indexFile
```
- `pageDirectory` must be a directory produced by the crawler (it must contain readable files `pageDirectory/.crawler` and `pageDirectory/1`). If those files cannot be read, querier exits with an error. 
- `indexFilename` must be readable. If it cannot be read, querier exits with an error. 
- Querier reads queries from `stdin`, one per line, until EOF. 

# Assumptions

The querier assumes that when you run it your pageDirectory argument doesn't end in a /, if you end your pageDirectory with a / (eg. "file/path/directory/"), it will be rejected as invalid.

The querier assumes that:

- pageDirectory has files named 1, 2, 3, ..., without gaps.
- The content of files in pageDirectory follow the format as defined in the specs

When you give the querier a page directory it needs to be in the form relative to the querier directory. For example to get data/letters because data and querier directories are in the same repo folder, you need to input ../data/letters to the querier

querier assumes that the docIDs in pageDirectory/n where n is 1,2,3... is a four digit number 

## Testing
Run tests via:
```bash
make test
```

Save test output via:
```bash
make test &> testing.out
```

# Notes
Querier ranks files according to the BNF evaluation in the requirements and design spec