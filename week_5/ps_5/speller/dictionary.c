// Done on March 14, 2023

// Implements a dictionary's functionality

#include <cs50.h>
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
}
node;

// TODO
// Choose number of buckets in hash table
// You will likely want to increase this depending on your hash function
const unsigned int N = LENGTH * 122; // 122 = ASCII value for 'z'

int wordcount = 0;

// Hash table = array of linked lists
node *table[N]; // [node1, node2, ...]

// Function 1
bool load(const char *dictionary)
// Takes char * aka string as argument, in our case the dictionary file
// Shall load dictionary into memory and return true if successful, else false (e.g. because not enough memory available or file couldn't be opened)
// Shall load words into a data-structure (e.g. hash table)
{
    // TODO
    // Open dictionary file via "fopen"
    FILE *file = fopen(dictionary, "r");

    // Remember to check if return value is NULL
    if (file == NULL)
    {
        return false;
    }

    char word[LENGTH + 1];
    // Read strings from dictionary file one at a time
    // Repeat until fscanf will return EOF (for "end of file") once it reaces end of file
    while (fscanf(file, "%s", word) != EOF) // fscanf(file pointer, read in a string, place you are going to read the word into)
    {
        // Create a new node for each word (incl. value & next pointer)
        // Allocate memory using malloc like this: node *n = malloc(sizeof(node));
        node *newnode = malloc(sizeof(node));

        // Remember to check if return value is NULL
        if (newnode == NULL)
        {
            return false;
        }

        // Copy word into node using strcpy (copies string from one location into another)
        // strcopy(n->word, "Hello") copies a string from source into destination (here destination = n->word)
        strcpy(newnode->word, word);

        // n->next = NULL; // If we don't know what comes next
        newnode->next = NULL;

        // Hash word to obtain a hash value
        // Use hash fuction from dictionary.c
        // Function takes a string and returns and index
        int hashindex = hash(word);

        // Check if head is pointing to NULL
        if (table[hashindex] == NULL)
        {
            table[hashindex] = newnode;
        }

        else
        {
            // Insert node into hash table at location given by hash function
            // Recall that hash table is an array of linked lists
            // Be sure to set pointers in the correct order
            newnode->next = table[hashindex];

            // Take new node, set its next pointer to be the first element in the linked list
            // After that you can reset head (previously first element in linked list) to be the new node that you last created
            // Repeat process for each word in the dictionary
            // Add new node to linked list
            table[hashindex] = newnode;
        }
        wordcount++;
    }
    // Close file to avoid memory leaks
    fclose(file);
    return true;
}

// Function 2
unsigned int hash(const char *word)
// Returns unsigned integer, aka integer that is not negative
// A hash function takes in a word, runs a hash function on it ("hashes" it), outputs a number corresponding to which bucket the word shall go into
// There are many ways to implement a hash function beyond using the first character (or characters) of a word
// Consider a hash function that uses a sum of ASCII values or the length of a word
// A good hash function tends to reduce “collisions” and has a fairly even distribution across hash table “buckets”
{
    // TODO
    // Improve this hash function. It currently only refers to the first letter of the word
    // With a huge dictionary, 26 buckets is not eough and we should probably check for the first two, three four letters of a word to determine a bucket
    // Input: word, with alphabetical characters and (possibley) apostrophes
    // Output: numerical index between 0 and N-1, inclusive
    // Deterministic (same input, same output every time)
    int total = 0;
    for (int i = 0; i < strlen(word); i++)
    {
        total += tolower(word[i]);
    }
    // Larger N means more buckets. If function ends up with a value greater than N, you can take the value %N to get a value in the appropriate range
    return (total % N);
}

// Function 3
unsigned int size(void)
// Shall return number of words in dictionary if loaded, else 0
// Way 1: Iterate over each linked list in our hash table, counting the number of nodes in the linked lists (Not used)
{
    // TODO
    // Way 2: Keep track of number of words we added to the dictionary thus far when loading the hashtable.
    return wordcount;
}

// Function 4
bool check(const char *word)
// Shall return true if word is in dictionary, else false
// You may assume that check will only be passed words that contain (uppercase or lowercase) alphabetical characters and possibly apostrophes.
{
    // TODO
    // Important: Should be case insensitive

    // Hash word to obtain a hash value
    int hashindex = hash(word);

    // Access linked list at that index in the hash table
    node *cursor = table[hashindex];
    while (cursor != NULL)
    {
        // Traverse linked list, looking for the word via strcasecmp (checks if two strings match)
        if (strcasecmp(cursor->word, word) == 0)
        {
            return true;
        }
        // How to traverse linked list? Using a cursor pointer set to first item in linked list
        // cursor = cursor->next keeps moving cursor form one node to the next, checking the node for the word
        cursor = cursor->next;
    }
    // When cursor reaches end of list, it is = NULL, which means the word wasn't found
    return false;
}

// Function 5
bool unload(void)
// Unloads dictionary from memory, returning true if successful, else false
{
    // TODO
    // Iterate over hash table, going over each of the linked lists and calling "free" on each of the nodes inside of those linked lists
    // Create additional tmp pointer (tmp = cursor) to store the address the cursor is pointing to, move cursor, free(tmp)
    // Don't free memory before you're done using it
    for (int i = 0; i < N; i++)
    {
        node *head = table[i];
        node *cursor = head;
        node *tmp = head;

        while (cursor != NULL)
        {
            cursor = cursor->next;
            free(tmp);
            tmp = cursor;
        }
    }
    return true;
}