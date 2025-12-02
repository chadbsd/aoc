#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <err.h>
#include <errno.h>

#include "helper.h"

int parse_rot(char **src);

struct lock {
	int cur, p;
};

enum {
	LEFT,
	RIGHT,
};

void
click(struct lock *l, int dir)
{
	if (dir == LEFT)
		l->cur--;
	if (dir == RIGHT)
		l->cur++;

	if (l->cur == 100) {
		l->cur = 0;
	}
	if (l->cur == -1) {
		l->cur = 99;
	}

#ifdef PART2
	if (l->cur == 0) l->p++;
#endif
}

void
rotate(struct lock *l, int rot)
{
	if (rot < 0) {
		while (rot < 0) {
			click(l, LEFT);
			rot++;
		}
	} else {
		while (rot > 0) {
			click(l, RIGHT);
			rot--;
		}
	}
#ifdef PART1
	if (l->cur == 0) l->p++;
#endif
}

int
main(void)
{
	int rot;
	char *src, *end;
	struct file f;
	struct lock l = {
		.cur = 50, .p = 0,
	};
	file_map(&f, "d1.input");
	src = f.map;
	end = src+f.size;

	while (src < end) {
		rot = parse_rot(&src);
		rotate(&l, rot);
	}
	printf("%d\n", l.p);
}
int
parse_rot(char **src)
{
	char dir = src[0][0];
	long num;
	(*src)++;
	errno = 0;
	num = strtol(*src, src, 10);
	if (errno != 0) err(1, "parsing num %p", *src);
	(*src)++;

	if (dir == 'L') return -(int)num;
	if (dir == 'R') return (int)num;
	err(1, "wtf?");
	return -1;
}
