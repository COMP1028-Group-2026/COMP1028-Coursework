#include <stdio.h>
#include <assert.h>
#include "../inverted_index.h"

int main(void)
{
    inverted_index *idx = index_create();
    assert(idx != NULL);

    index_add(idx, "energy", 0);
    index_add(idx, "solar", 0);
    index_add(idx, "energy", 0);
    index_add(idx, "energy", 1);

    const index_entry *e = index_lookup(idx, "energy");
    assert(e != NULL);
    assert(e->postingCount == 2);
    assert(e->postings[0].documentId == 0);
    assert(e->postings[0].termFrequency == 2);
    assert(e->postings[1].documentId == 1);
    assert(e->postings[1].termFrequency == 1);

    assert(index_lookup(idx, "solar")->postingCount == 1);
    assert(index_lookup(idx, "banana") == NULL);

    printf("All tests passed.\n");
    index_free(idx);
    
    return 0;
}