#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "indexer.h"


static unsigned long hash_function(const char* str, int table_size) 
{
    unsigned long hash = 5381;
    int c;
    while ((c = *str++)) 
    {
        hash = ((hash << 5) + hash) + c; 
    }
    return hash % table_size;
}

// Creates a new DocNode
static DocNode* create_doc_node(const char* doc_name) 
{
    DocNode* new_node = malloc(sizeof(DocNode));
    if (new_node == NULL) return NULL;
    new_node->doc_name = strdup(doc_name);
    new_node->frequency = 1;
    new_node->next = NULL;
    return new_node;
}

// Creates a new WordNode
static WordNode* create_word_node(const char* word) 
{
    WordNode* new_node = malloc(sizeof(WordNode));
    if (new_node == NULL) return NULL;
    new_node->word = strdup(word);
    new_node->next = NULL;
    new_node->doc_list = NULL;
    return new_node;
}

// Creates the main hash table
HashTable* create_hash_table(int size) 
{
    HashTable* new_table = malloc(sizeof(HashTable));
    if (new_table == NULL) return NULL;

    new_table->size = size;
    // Calloc initializes all pointers to NULL
    new_table->table = calloc(size, sizeof(WordNode*)); 
    if (new_table->table == NULL) 
    {
        free(new_table);
        return NULL;
    }
    return new_table;
}

// Main function to add a word
void index_add_word(HashTable* index, const char* word, const char* doc_name) 
{
    unsigned long hash_index = hash_function(word, index->size);
    
    WordNode* current_word = index->table[hash_index];
    WordNode* prev_word = NULL;

    // 1. Find the word in the hash bucket
    while (current_word != NULL) 
    {
        if (strcmp(current_word->word, word) == 0) 
        {
            break; // Word found
        }
        prev_word = current_word;
        current_word = current_word->next;
    }

    // 2. If word is not found, create it
    if (current_word == NULL) 
    {
        current_word = create_word_node(word);
        if (prev_word == NULL) 
        {
            // It's the first word in this bucket
            index->table[hash_index] = current_word;
        } 
        else 
        {
            // Add to end of collision chain
            prev_word->next = current_word;
        }
    }

    // 3. Find the document in the word's doc_list
    DocNode* current_doc = current_word->doc_list;
    DocNode* prev_doc = NULL;
    while (current_doc != NULL) 
    {
        if (strcmp(current_doc->doc_name, doc_name) == 0) 
        {
            break; // Document found
        }
        prev_doc = current_doc;
        current_doc = current_doc->next;
    }

    // 4. Update frequency or add new doc
    if (current_doc != NULL) 
    {
        // Document found, just increment frequency
        current_doc->frequency++;
    } 
    else 
    {
        // Document not found, add it to the list
        DocNode* new_doc = create_doc_node(doc_name);
        if (prev_doc == NULL) 
        {
            // First document for this word
            current_word->doc_list = new_doc;
        } else 
        {
            // Add to end of doc list
            prev_doc->next = new_doc;
        }
    }
}

// Helper to print the index
void print_index(HashTable* index) {
    printf("\n--- INVERTED INDEX ---\n");
    for (int i = 0; i < index->size; i++) {
        WordNode* word = index->table[i];
        while (word != NULL) {
            printf("Word: [%s]\n", word->word);
            DocNode* doc = word->doc_list;
            while (doc != NULL) {
                printf("  -> %s (freq: %d)\n", doc->doc_name, doc->frequency);
                doc = doc->next;
            }
            word = word->next;
        }
    }
    printf("--- END OF INDEX ---\n");
}

// Helper to free all memory
void free_index(HashTable* index) {
    for (int i = 0; i < index->size; i++) {
        WordNode* word = index->table[i];
        while (word != NULL) {
            // Free the doc list first
            DocNode* doc = word->doc_list;
            while (doc != NULL) {
                DocNode* temp_doc = doc;
                doc = doc->next;
                free(temp_doc->doc_name);
                free(temp_doc);
            }
            
            // Free the word node
            WordNode* temp_word = word;
            word = word->next;
            free(temp_word->word);
            free(temp_word);
        }
    }
    free(index->table);
    free(index);
}