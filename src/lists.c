#include "include/lists.h"


IntList * create_list()
{
	IntList * list = calloc( 1, sizeof( IntList ) );
	list->capacity = 0;
	list->count = 0;
	return list;
}


bool resize_list( IntList * list )
{
	size_t new_capacity = list->capacity *= 2;
	if( new_capacity == 0 ) new_capacity++;
	i32 * temp = realloc( list->items, new_capacity * sizeof( i32 ) );
	if( !temp ) return false;
	list->items = temp;
	list->capacity = new_capacity;
	return true;
}


bool append_to_list( IntList * list, i32 value )
{
	if( value == -1 ) return false;
	if( list->count >= list->capacity ) if( !resize_list( list ) ) return false;
	list->items[list->count++] = value;
	return true;
}


u0 delete_list( IntList * list  )
{
	free( list->items );
	free( list );
	return;
}
