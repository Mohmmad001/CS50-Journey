// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
const unsigned int N = 1550;

// Hash table
node *table[N];

int size_of_dictionary = 0;

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // TODO
    int index, i = 0;

    index = hash(word);

    node *crusor;

    crusor = table[index];

    while (crusor != NULL)
    {
        if (strcasecmp(word, crusor->word) == 0)
        {
            return true;
        }

        crusor = crusor->next;
    }
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    int index = 0;

    index += 29 * (toupper(word[0]) - 'A');

    if (word[1] != '\0')
    {

        index += 33 * (toupper(word[1]) - 'A');
    }

    return index % N; // to be sure it is within the range
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{

    int index;
    FILE *Dictionary = fopen(dictionary, "r");

    if (Dictionary == NULL)
    {
        return false;
    }

    char *word1 = malloc(45 * sizeof(char));
    while (fscanf(Dictionary, "%s", word1) != EOF)
    {
        node *n = malloc(sizeof(node));

        if (n == NULL)
        {
            return false;
        }

        strcpy(n->word, word1);
        index = hash(n->word);
        n->next = table[index];
        table[index] = n;
        size_of_dictionary++;
    }
    free(word1);
    fclose(Dictionary);

    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    if (size_of_dictionary > 0)
    {
        return size_of_dictionary;
    }

    else
    {

        return 0;
    }
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // TODO
    node *crusor;
    node *temp;
    int i = 0;

    while (i < N)
    {
        crusor = table[i];
        temp = crusor;

        while (crusor != NULL)
        {
            crusor = crusor->next;
            free(temp);
            temp = crusor;
        }

        i++;
    }

    if (i == N)
    {
        return true;
    }

    else
    {
        return false;
    }
}
