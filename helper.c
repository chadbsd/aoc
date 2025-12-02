#include <unistd.h>
#include <fcntl.h>
#include <err.h>
#include <sys/stat.h>
#include <sys/mman.h>

#include "helper.h"

void
file_map(struct file *f, const char *path)
{
	int fd;
	void *ret;
	struct stat st;

	fd = open(path, O_RDONLY);
	if (fd == -1) err(1, "open(%s)", path);

	if (fstat(fd, &st) == -1) err(1, "fstat(%s)", path);

	ret = mmap(NULL, st.st_size, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd, 0);
	if (ret == MAP_FAILED) err(1, "mmap(%s)", path);

	f->map = (char*)ret;
	f->size = st.st_size;
	f->fd = fd;
}
