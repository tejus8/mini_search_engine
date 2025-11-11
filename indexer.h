#ifndef INDEXER_H
#define INDEXER_H

// Represents a single document in the postings list
typedef struct DocNode 
{
    char* doc_name;          // e.g., "doc1.txt"
    int frequency;           // How many times the word appears in this doc
    struct DocNode* next;
} DocNode;

typedef struct WordNode 
{
    char* word;              // The word itself (e.g., "hello")
    struct WordNode* next;   // For handling hash collisions (chaining)
    DocNode* doc_list;       // Head of the linked list of documents
} WordNode;

// The main Inverted Index structure (a Hash Table)
typedef struct 
{
    int size;                // Size of the hash table array
    WordNode** table;        // The array of (WordNode*)
} HashTable;

HashTable* create_hash_table(int size);

void index_add_word(HashTable* index, const char* word, const char* doc_name);

void print_index(HashTable* index);

void free_index(HashTable* index);

#endif // INDEXER_H