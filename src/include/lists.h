#ifndef LISTS_H
#define LISTS_H

#include "global.h"
#include <stdlib.h>

typedef struct
{
	i32 * items;
	size_t count;
	size_t capacity;
}IntList;


IntList * create_list();
bool append_to_list( IntList * list, i32 value );
u0 delete_init_list( IntList * list  );


#endif
