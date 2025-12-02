#pragma once
struct file {
		int fd;
		char *map;
		size_t size;
};

void file_map(struct file *, const char *);
