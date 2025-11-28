#if 0

#ifndef MEMMON_H
#define MEMMON_H

#include <new>

void* operator new(std::size_t size, const char *file, int line) throw (std::bad_alloc);
void* operator new[](std::size_t size, const char *file, int line) throw (std::bad_alloc);

#define new new(__FILE__,__LINE__)

#endif

#endif
