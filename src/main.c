/* main.c */

/* TODO:
 * 1) * Сделать более удобной работу с их координатами
 *    * При их отображении можно передвигаться между чанками по высоте
 *    * Переосмыслить функции для работы с чанками. Надо сделать их простыми в
 *      использовании в основной программе
 * 2) Перемещение по карте с догрузкой чанков
 * 3) Работа с шумами
 * 4) Сохранение чанков (желательна возможность их удалять в начале программы)
 */

#include <ncurses.h>
#include <math.h>

#define CHUNK_SIZE 16
const int RENDER_DISTANCE = 2;

struct position {
	int x;
	int y;
	int z;
};

struct chunk {
	char chunk_data[CHUNK_SIZE][CHUNK_SIZE][CHUNK_SIZE];
	struct position pos;
};

void chunk_gen(struct chunk *chunk);
void show_chunk_layer(struct chunk *chunk, int lvl);
int chunk_gen_logic(struct position chunk_pos, struct position local_pos);

void show_chunk_layer(struct chunk *chunk, int lvl)
{
	const int CHUNK_AMOUNT = 2 * RENDER_DISTANCE - 1;
	const int SIDE = CHUNK_SIZE * CHUNK_AMOUNT;
	int chunk_number;
	int local_i, local_j;

	for (int i = 0; i < SIDE; i++) {
		for (int j = 0; j < SIDE; j++) {
			local_i = i % CHUNK_SIZE;
			local_j = j % CHUNK_SIZE;

			chunk_number = CHUNK_AMOUNT * (i / CHUNK_SIZE)
			               + j / CHUNK_SIZE;
			//printf("[%d %d %d] ", i, j, chunk_number);
			addch(chunk[chunk_number].chunk_data[lvl][local_i]
			                                         [local_j]);
			//addch(local_i + '0');
		}

		addch('\n');
	}

	return;
}

int chunk_gen_logic(struct position chunk_pos, struct position local_pos)
{
	int result = ' ';

	if (2 * sin((float)(chunk_pos.x * CHUNK_SIZE + local_pos.x) / 2) +
	    2 * sin((float)(chunk_pos.y * CHUNK_SIZE + local_pos.y) / 5) + 5.0f >=
	    (float)chunk_pos.z * CHUNK_SIZE + local_pos.z) {

		result = '*';
	}

	return result;
}

void chunk_gen(struct chunk *chunk)
{
	struct position local_pos;
	int ch = 0;

	for (int i = 0; i < CHUNK_SIZE * CHUNK_SIZE * CHUNK_SIZE; i++) {
		local_pos.x = (i % CHUNK_SIZE);
		local_pos.y = (i / CHUNK_SIZE) % CHUNK_SIZE;
		local_pos.z = (i / CHUNK_SIZE) / CHUNK_SIZE;

		ch = chunk_gen_logic(chunk->pos, local_pos);
		chunk->chunk_data[local_pos.z][local_pos.y][local_pos.x] = ch;
	}

	return;
}

int lvl_recalculate(int ch, int lvl)
{
	lvl += ch == KEY_UP ? 1 : 0;
	lvl -= ch == KEY_DOWN ? 1 : 0;
	lvl = lvl < 0 ? 0 : lvl;
	lvl = lvl >= CHUNK_SIZE ? CHUNK_SIZE - 1 : lvl;

	return lvl;
}

void chunk_init(struct chunk *chunk)
{
	const int SIDE = 2 * RENDER_DISTANCE - 1;

	for (int i = 0; i < pow(2 * RENDER_DISTANCE - 1, 3); i++) {
		chunk[i].pos.x = (i % SIDE);
		chunk[i].pos.y = (i / SIDE) % SIDE;
		chunk[i].pos.z = (i / SIDE) / SIDE;

		chunk_gen(&(chunk[i]));
	}

	return;
}

int main(void)
{
	struct chunk *chunk = (struct chunk *)calloc(
	                       pow(2 * RENDER_DISTANCE - 1, 3),
	                       sizeof(struct chunk));
	int ch, lvl = 8;

	chunk_init(chunk);

	initscr();
	cbreak();
	noecho();
	keypad(stdscr, TRUE);

	while (1) {
		ch = getch();

		clear();

		lvl = lvl_recalculate(ch, lvl);
		show_chunk_layer(chunk, lvl);

		if (ch == 'q')
			break;

		refresh();
	}

	endwin();

	return 0;
}
