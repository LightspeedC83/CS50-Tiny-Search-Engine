Build querier with 
```bash
make querier
```

Run querier with 
```bash
./querier pageDirectory indexFile
```

The querier assumes that when you run it your pageDirectory argument doesn't end in a /, if you end your pageDirectory with a / (eg. "file/path/directory/"), it will be rejected as invalid.

The querier assumes that:

- pageDirectory has files named 1, 2, 3, ..., without gaps.
- The content of files in pageDirectory follow the format as defined in the specs

When you give the querier a page directory it needs to be in the form relative to the querier directory. For example to get data/letters because data and querier directories are in the same repo folder, you need to input ../data/letters to the querier

querier assumes that the docIDs in pageDirectory/n where n is 1,2,3... is a four digit number 