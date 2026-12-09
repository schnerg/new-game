#include "include/main.h"
#include "include/lists.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <stdlib.h>

#define CELL_SIZE 32.0f

//entities
//---------------------------------


#define ENTITY_LIMIT 100

#define NONE 			0b00000000000000000000000000000000
#define POSITION 	0b00000000000000000000000000000001
#define VISUAL 		0b00000000000000000000000000000010


enum{
	PLAYER_ID = 0,
	ENTITY_TYPE_COUNT
}EntityID;


typedef struct
{
	SDL_FRect pos;
	f64 rotation;
}Position;

typedef struct
{
	u32 mask;
	i32 type;
	Position position;
}Template;


typedef struct
{
	Template templates[ENTITY_TYPE_COUNT];
	u32 * mask;
	i32 * type;
	Position * position;
}EntityManager;


EntityManager * create_entity_mangager()
{
	EntityManager * em = calloc( 1, sizeof( EntityManager ) );
	em->mask = calloc( ENTITY_LIMIT, sizeof( u32 ) );
	em->type = calloc( ENTITY_LIMIT, sizeof( i32 ) );
	em->position = calloc( ENTITY_LIMIT, sizeof( Position ) );

	for( i32 i = 0; i < ENTITY_LIMIT; i++ )
		em->mask[i] = NONE;

	em->templates[PLAYER_ID] = (Template)
	{
		.mask = (u32)( POSITION | VISUAL ),
		.type = (i32)( PLAYER_ID ),
		.position = (Position){ .pos = (SDL_FRect){ .x = 0, .y = 0, .w = CELL_SIZE, .h = CELL_SIZE,  }, .rotation = 0  }
 	};
	return em;
}

i32 get_id( EntityManager * em )
{
	for( i32 i = 0; i < ENTITY_LIMIT; i++ )
		if( em->mask[i] == NONE )
			return i;
	return -1;
}


i32 create_entity( EntityManager * em, i32 entity_type_id, i32 x, i32 y )
{
	i32 id = get_id( em );
	if( entity_type_id < 0 || entity_type_id >= ENTITY_TYPE_COUNT ) return -1;

	Template temp = em->templates[entity_type_id];
	em->mask[id] = temp.mask;
	em->type[id] = temp.type;
	em->position[id] = temp.position;

	em->position[id].pos.x = x;
	em->position[id].pos.y = y;
	
	return id;
}

u0 destroy_entitiy_manager( EntityManager * em )
{
	free( em->position );
	free( em->mask );
	free( em->type );
	free( em );
	return;
}

//---------------------------------

// systems
//---------------------------------

u0 render_entity( SDL_Renderer * renderer, EntityManager * em, IntList * entities )
{
	SDL_SetRenderDrawColor( renderer, 0, 0, 0, 255 );
	u32 required = ( POSITION | VISUAL );

	for( size_t i = 0; i < entities->count; i++  )
	{
		i32 id = entities->items[i];
		if( ( em->mask[id] & required ) != required )
			continue;
		SDL_RenderFillRect( renderer, &em->position[id].pos );
	}
	return;
}


//---------------------------------


typedef struct
{
	i32 window_width, window_height;
	SDL_Window * window;
	SDL_Renderer * renderer;
	EntityManager * em;
	IntList * entities;
	bool done;
}GameState;


u0 init( GameState * state )
{
	state->window_width = 640;
	state->window_height = 360;
	state->window = SDL_CreateWindow( "Overworld", state->window_width, state->window_height, SDL_WINDOW_MAXIMIZED | SDL_WINDOW_RESIZABLE );
	state->renderer = SDL_CreateRenderer( state->window, NULL );
	state->done = false;
	state->em = create_entity_mangager();
	state->entities = create_list();
	append_to_list( state->entities, create_entity( state->em, PLAYER_ID, 50, 50 ) );
	return;
}


u0 update( GameState *state )
{
	SDL_Event e;
	while( SDL_PollEvent( &e ) )
	{
		switch ( e.type ) 
		{
			case SDL_EVENT_QUIT:
			{
				state->done = true;
			}break;
		}
	}
	return;
}


u0 render( GameState * state )
{
	SDL_SetRenderDrawColor( state->renderer, 50, 50, 200, 255 );
	SDL_RenderClear( state->renderer );
	render_entity( state->renderer, state->em, state->entities );
	SDL_RenderPresent( state->renderer );
	return;
}


u0 quit( GameState * state )
{
	SDL_DestroyWindow( state->window );
	SDL_DestroyRenderer( state->renderer );
	return;
}


int main()
{
	GameState state;
	init( &state );
	while( !state.done )
	{
		update( &state );
		render( &state );
	}
	quit( &state );
	return 0;
}
