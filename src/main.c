/* main.c */

#include <ncurses.h>
#include <math.h>
#include <stdlib.h>
#include "generator.h"

int main(void)
{
	struct position player_pos = {0, 0, 0};
	int ch, lvl = 0;

	struct chunk *loaded_chunks = init_chunks();
	get_chunks(loaded_chunks, &player_pos);

	initscr();
	cbreak();
	noecho();
	keypad(stdscr, TRUE);

	while (1) {
		ch = getch();

		clear();

		lvl = lvl_recalculate(ch, lvl);
		show_chunk_layer(loaded_chunks, lvl);

		if (ch == 'q')
			break;

		refresh();
	}

	deinit_chunks(loaded_chunks);
	endwin();

	return 0;
}
