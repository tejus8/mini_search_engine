#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <dirent.h> 
#include "indexer.h" 
#include "search.h"

// ...
// (The process_file and load_files_from_directory functions stay exactly the same)
// ...

void process_file(const char* filepath, const char* doc_name, HashTable* index) {
    // ... (This function is unchanged from Phase 3)
    printf("--- Indexing file: %s ---\n", filepath);
    FILE* file = fopen(filepath, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    fseek(file, 0, SEEK_END);
    long fsize = ftell(file);
    fseek(file, 0, SEEK_SET);
    char* content = malloc(fsize + 1);
    if (content == NULL) {
        perror("Error allocating memory");
        fclose(file);
        return;
    }
    fread(content, 1, fsize, file);
    content[fsize] = '\0';
    fclose(file);
    char* mutable_content = strdup(content);
    if(mutable_content == NULL) {
        perror("Error duplicating content");
        free(content);
        return;
    }
    char* token;
    const char* delimiters = " \t\n\r\v\f.,;:!?\"'()-[]{}<>"; 
    token = strtok(mutable_content, delimiters);
    while (token != NULL) {
        for (int i = 0; token[i]; i++) {
            token[i] = tolower(token[i]);
        }
        if (strlen(token) > 0) {
            index_add_word(index, token, doc_name);
        }
        token = strtok(NULL, delimiters);
    }
    free(content);
    free(mutable_content);
}

void load_files_from_directory(const char* dir_path, HashTable* index) {
    // ... (This function is unchanged from Phase 3)
    DIR* d;
    struct dirent* dir;
    d = opendir(dir_path);
    if (d == NULL) {
        perror("Error opening directory");
        fprintf(stderr, "Please ensure the '%s' directory exists.\n", dir_path);
        return;
    }
    printf("Loading files from: %s\n\n", dir_path);
    while ((dir = readdir(d)) != NULL) {
        const char* ext = strrchr(dir->d_name, '.');
        if (ext != NULL && strcmp(ext, ".txt") == 0) {
            char filepath[512];
            snprintf(filepath, sizeof(filepath), "%s/%s", dir_path, dir->d_name);
            process_file(filepath, dir->d_name, index);
        }
    }
    closedir(d);
}

// --- NEW HELPER FUNCTION FOR qsort() ---
/**
 * @brief Comparison function for qsort to sort DocNodes by frequency.
 *
 * Sorts in DESCENDING order (highest frequency first).
 */
static int compare_docs(const void* a, const void* b) {
    // a and b are pointers to elements in our array,
    // which are (DocNode*). So we cast them to (DocNode**).
    DocNode* docA = *(DocNode**)a;
    DocNode* docB = *(DocNode**)b;

    // To sort descending, subtract A's freq from B's freq.
    // (If B > A, result is positive, so B comes first)
    return docB->frequency - docA->frequency;
}

// --- UPDATED FUNCTION ---
/**
 * @brief Starts the interactive query loop for the user.
 * @param index The built inverted index.
 */
void start_query_loop(HashTable* index) {
    char query_buffer[256];

    printf("\n--- Mini Search Engine ---\n");
    printf("Enter a search term (or 'exit' to quit).\n");

    while (1) {
        printf("\nQuery> ");
        if (fgets(query_buffer, sizeof(query_buffer), stdin) == NULL) {
            break; 
        }
        query_buffer[strcspn(query_buffer, "\n")] = 0;

        if (strcmp(query_buffer, "exit") == 0) {
            printf("Goodbye!\n");
            break;
        }
        if (strlen(query_buffer) == 0) {
            continue;
        }

        DocNode* results = search_word(index, query_buffer);

        if (results == NULL) {
            printf("Search term '%s' not found.\n", query_buffer);
        } else {
            printf("Search results for '%s' (Ranked by frequency):\n", query_buffer);

            // --- START: Sorting Logic (Phase 5) ---
            
            // 1. Count the number of results
            int count = 0;
            for (DocNode* doc = results; doc != NULL; doc = doc->next) {
                count++;
            }

            // 2. Create an array to hold pointers to the DocNodes
            DocNode** sorted_results = malloc(count * sizeof(DocNode*));
            if (sorted_results == NULL) {
                perror("Failed to allocate memory for sorting");
                continue; // Skip this query
            }

            // 3. Copy the pointers from the linked list into the array
            int i = 0;
            for (DocNode* doc = results; doc != NULL; doc = doc->next) {
                sorted_results[i++] = doc;
            }

            // 4. Sort the array using qsort
            qsort(sorted_results, count, sizeof(DocNode*), compare_docs);

            // 5. Print the sorted array
            for (i = 0; i < count; i++) {
                printf("  %d. %s (frequency: %d)\n", 
                       i + 1, 
                       sorted_results[i]->doc_name, 
                       sorted_results[i]->frequency);
            }

            // 6. Free the temporary array (NOT the nodes, just the array)
            free(sorted_results);
            
            // --- END: Sorting Logic ---
        }
    }
}

/**
 * @brief Main entry point
 */
int main() {
    const char* doc_directory = "docs";
    const int HASH_TABLE_SIZE = 100;

    HashTable* index = create_hash_table(HASH_TABLE_SIZE);
    if (index == NULL) {
        fprintf(stderr, "Failed to create index.\n");
        return 1;
    }

    load_files_from_directory(doc_directory, index);
    start_query_loop(index); 
    free_index(index);

    return 0;
}