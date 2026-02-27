The main module of the querier:
- input checking on the querier command line call
- checks that pageDirectory has .crawler and a 1 file
- checks that indexFilename can be read
- reads indexFilename and calls index_loadIndex() to load in the index datastructure
- calls query_loop()
- returns 0 on success if nothing else happens

the query_loop() function:
- reads stdin until it reads EOF 
- calls helper functions is_all_alpha() and  is_blank_line() for input processing
- uses word.h module to normalize the input line
- calls helper function split_words() to create an array of words
- checks that no two keywords are next to eachother and that keywords don't start or end the query


