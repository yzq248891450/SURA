#ifndef _RSN_MMAP_H_
#define _RSN_MMAP_H_

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include "rsn_def.h"

/*
 * mmap physical address to virtual address.
 */
void* rsn_mmap(u_long pstart, u_int size);
void* rsn_mmapro(u_long paddr, u_int size);
void* rsn_linux_mmap(int fd, int size);


#endif
