#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <err.h>
#include <errno.h>

#include "helper.h"

struct range {
	uint64_t start, end;
};

void get_range(char **src, struct range *r);

int
repeats(char *buf, int len)
{
	static int t[128];
	int prev = 0, i = 1;
	memset(t, 0, 128*sizeof(int));

	while (i < len) {
		if (buf[i] == buf[prev]) {
			prev++;
			t[i] = prev;
			i++;
		} else {
			if (prev != 0)
				prev = t[prev - 1];
			else {
				t[i] = 0;
				i++;
			}
		}
	}

	int last = t[len - 1];
	size_t patlen = len - last;

	if (last > 0 && (len % patlen) == 0)
		return 1;
	return 0;
}

uint64_t
check(uint64_t num)
{
	int len, diff;
	static char buf[128];

	len = snprintf(buf, 128, "%llu", num);
#ifdef PART1
	if (len % 2) return 0;

	diff = len / 2;
	
	if (memcmp(buf, buf+diff, diff) == 0) {
#elif defined(PART2)
	if (repeats(buf, len)) {
#endif
		return num;
	}
	
	return 0;
}

uint64_t
check_range(struct range r)
{
	uint64_t ret = 0;
	for (uint64_t s = r.start; s < r.end; s++)
		ret += check(s);
	return ret;
}

int
main(void)
{
	uint64_t res = 0;
	char *src, *end;
	struct file f;
	struct range r;

	file_map(&f, "d2.input");
	src = f.map;
	end = src+f.size;
	while (src < end) {
		get_range(&src, &r);
		res += check_range(r);
	}
	printf("%llu\n", res);
	return 0;
}

void
get_range(char **src, struct range *r)
{
	errno = 0;
	r->start = strtol(*src, src, 10);
	if (errno != 0) err(1, "strtol");
	(*src)++;
	r->end = strtol(*src, src, 10);
	if (errno != 0) err(1, "strtol");
	(*src)++;
}
