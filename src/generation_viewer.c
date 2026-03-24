/* generation_viewer.c */

#include <ncurses.h>
#include "generator.h"

void show_chunk_layer(struct chunk *loaded_chunks, int lvl)
{
	const int SIDE = 2 * RENDER_DISTANCE - 1;
	const int BLOCK_SIDE = CHUNK_SIZE * SIDE;
	int chunk_index, block_index;
	char ch;

	for (int i = 0; i < BLOCK_SIDE; i++) {
		for (int j = 0; j < BLOCK_SIDE; j++) {
			chunk_index = (lvl / CHUNK_SIZE) * SIDE * SIDE +
			            (i / CHUNK_SIZE) * SIDE + (j / CHUNK_SIZE);

			block_index = (lvl % CHUNK_SIZE) * CHUNK_SIZE *
			           CHUNK_SIZE + (i % CHUNK_SIZE) * CHUNK_SIZE +
			                                      (j % CHUNK_SIZE);

			ch = loaded_chunks[chunk_index].chunk_data
			                                         [block_index];

			addch(ch);
		}

		addch('\n');
	}

	printw("%d", lvl);

	return;
}

int lvl_recalculate(int ch, int lvl)
{
	const int FLOOR = 0;
	const int CEILLING = RENDER_DISTANCE * CHUNK_SIZE - 1;

	lvl += ch == KEY_UP ? 1 : 0;
	lvl -= ch == KEY_DOWN ? 1 : 0;
	lvl = lvl < FLOOR ? FLOOR : lvl;
	lvl = lvl >= CEILLING ? CEILLING : lvl;

	return lvl;
}
