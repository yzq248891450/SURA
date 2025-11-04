#include <errno.h>
#include <sys/mman.h>
#include "rsn_mmap.h"

static int _rsn_fdmem = -1;

void*
rsn_mmap(u_long paddr, u_int size)
{
	void *addr;

	if (_rsn_fdmem < 0) {
		_rsn_fdmem = open("/dev/mem", O_RDWR);
		if (_rsn_fdmem < 0) {
			printf("open: %s\n", strerror(errno));
			return NULL;
		}
	}

	addr = mmap(NULL, size, PROT_READ|PROT_WRITE,
                    MAP_SHARED, _rsn_fdmem, paddr);
	if (addr == MAP_FAILED) {
		printf("mmap: %s\n", strerror(errno));
		return NULL;
	}

	return addr;
}

void*
rsn_mmapro(u_long paddr, u_int size)
{
	void *addr;

	if (_rsn_fdmem < 0) {
		_rsn_fdmem = open("/dev/mem", O_RDWR);
		if (_rsn_fdmem < 0) {
			printf("[%s]open: %s\n", __func__,
				strerror(errno));
			return NULL;
		}
	}

	addr = mmap(NULL, size, PROT_READ, MAP_SHARED, 
		_rsn_fdmem, paddr);
	if (addr == MAP_FAILED) {
		printf("[%s]mmap: %s\n", __func__, 
			strerror(errno));
		return NULL;
	}

	return addr;
}

void*
rsn_linux_mmap(int fd, int size)
{
	void *p;

	p = mmap(NULL, size, PROT_READ, MAP_SHARED, fd, 0);
	return (p != MAP_FAILED) ? p : NULL;
}

