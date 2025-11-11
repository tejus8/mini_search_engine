#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "search.h"


static unsigned long hash_function(const char* str, int table_size) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; 
    }
    return hash % table_size;
}

static void normalize_query(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

DocNode* search_word(HashTable* index, const char* query) {
    // 1. Create a mutable copy of the query to normalize
    char* normalized_query = strdup(query);
    if (normalized_query == NULL) {
        perror("Error duplicating query");
        return NULL;
    }
    normalize_query(normalized_query);

    // 2. Hash the normalized query to find the correct bucket
    unsigned long hash_index = hash_function(normalized_query, index->size);

    // 3. Traverse the chain (linked list) in that bucket
    WordNode* current_word = index->table[hash_index];
    while (current_word != NULL) {
        if (strcmp(current_word->word, normalized_query) == 0) {
            // --- Word Found! ---
            free(normalized_query);
            return current_word->doc_list; // Return the list of documents
        }
        current_word = current_word->next;
    }

    // --- Word Not Found ---
    free(normalized_query);
    return NULL;
}