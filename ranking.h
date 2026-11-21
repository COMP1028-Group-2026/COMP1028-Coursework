#ifndef RANKING_H
#define RANKING_H

#include "common_struct.h"

void rank_documents(inverted_index *idx , char query[] , results *output);

#endif