#ifndef SEARCH_H
#define SEARCH_H

#include "indexer.h" 

DocNode* search_word(HashTable* index, const char* query);

#endif