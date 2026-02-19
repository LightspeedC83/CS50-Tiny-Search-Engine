The indexer assumes that when you run it your pageDirectory argument doesn't end in a /, if you end your pageDirectory with a / (eg. "file/path/directory/"), it will be rejected as invalid.

The indexer assumes that:

- pageDirectory has files named 1, 2, 3, ..., without gaps.
- The content of files in pageDirectory follow the format as defined in the specs