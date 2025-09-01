// Implements a dictionary's functionality

#include "dictionary.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// Choose number of buckets in hash table
const unsigned int N = 9999;

// Keep track of words in dict
unsigned int word_count = 0;

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // Point to the correct hash table nested list
    node *ptr = table[hash(word)];

    // While pointer is not null
    while (ptr != NULL)
    {
        // Case-insensitive comparison for arg word and ptr word
        if (strcasecmp(ptr->word, word) == 0)
        {
            return true;
        }
        // Check next in list
        ptr = ptr->next;
    }

    // If no word in list matches, return false
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{

    int running_sum = 0;
    // Sum each character multiplied by position in word to a running sum
    for (int i = 0, n = strlen(word); i < n; i++)
    {
        if (!isalpha(word[i]))
        {
            continue;
        }
        running_sum += (toupper(word[i]) - 'A') * i;
    }

    // Hash running sum of words cahrs to mod N
    int calc = running_sum % N;

    return calc;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // Open file in read mode and check if NULL
    FILE *file = fopen(dictionary, "r");
    if (file == NULL)
    {
        printf("Could not open dictionary");
        return false;
    }

    // Initialize variable for word
    char word[LENGTH + 1];

    // Scan through file and for each word
    while (fscanf(file, "%s", word) == 1)
    {
        // Increment word count
        word_count++;

        // Allocate memory for a new node
        node *temp = malloc(sizeof(node));

        // Copy word into new node
        strcpy(temp->word, word);

        // Make sure next is NULL
        temp->next = NULL;

        // Hash word
        unsigned int hash_value = hash(word);

        // Check if hash exists in table
        if (table[hash_value] == NULL)
        {
            table[hash_value] = temp;
        }
        else
        {
            temp->next = table[hash_value];
            table[hash_value] = temp;
        }
    }
    fclose(file);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    return word_count;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // Free all nodes in linked list

    for (int i = 0, n = N; i < n; i++)
    {
        node *ptr = table[i];
        while (ptr != NULL)
        {
            node *next = ptr->next;
            free(ptr);
            ptr = next;
        }
    }
    return true;
}
