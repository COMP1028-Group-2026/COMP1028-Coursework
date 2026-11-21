#include <string.h>
#include "stopwords.h"

static const char *stopwords[] = {
    "a","an","the","and"
};

#define NUM_STOPWORDS (sizeof(stopwords) / sizeof(stopwords[0]))

int is_stopword(const char *word)
{
    for (size_t i = 0; i < NUM_STOPWORDS; i++)
    {
        if(strcmp(word, stopwords[i]) == 0)
            return 1;
    }
    return 0;
}