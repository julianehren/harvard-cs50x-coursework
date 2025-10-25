// Declares a dictionary's functionality

#ifndef DICTIONARY_H
#define DICTIONARY_H

#include <stdbool.h>                    // file in which bool itself is defined

// Maximum length for a word
// (e.g., pneumonoultramicroscopicsilicovolcanoconiosis)
#define LENGTH 45                       // defines constant called LENGTH with value of 45

// Prototypes
bool check(const char *word);           // bool check(const string word);
unsigned int hash(const char *word);    // unsigned int hash(const string word);
bool load(const char *dictionary);      // bool load(const char *dictionary);
                                        // const, meanwhile, just says that those strings, when passed in as arguments, must remain constant; you won’t be able to change them, accidentally or otherwise!
unsigned int size(void);
bool unload(void);

#endif // DICTIONARY_H
