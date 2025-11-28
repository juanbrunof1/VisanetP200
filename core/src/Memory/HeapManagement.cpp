#if 0

#include "HeapManagement.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#ifdef _VRXEVO
#include <svc.h>
#define fprintf(a,b) dbprintf(b)
#endif

#undef new



/*
struct STR_MEM_RECORD {
	int pointer;
	size_t size;
	std::string filenameNew;
	int lineNew;

};

std::map <int, STR_MEM_RECORD> memRecords;
*/

void* operator new(std::size_t size, const char *file, int line) throw (std::bad_alloc)
{
	//STR_MEM_RECORD memRecord;
	void *mem=malloc(size);
	fprintf(stderr,"operator new: %p file %s:%d\n",mem,file,line);


	void* ptr = malloc(size);
   //LOGF_TRACE("NEW %d bytes   filename=%s  line=%d", size, filename, line);
/*
   memRecord.pointer = (int)ptr;
   memRecord.size = size;
   memRecord.filenameNew = file;
   memRecord.lineNew = line;
   memRecords[(int)ptr] = memRecord;
*/
   return mem;
}

void* operator new[](std::size_t size, const char *file, int line) throw (std::bad_alloc)
{
   void *mem=malloc(size);
   fprintf(stderr,"operator new[]: %p file %s:%d\n",mem,file,line);
   return mem;
}

void* operator new(std::size_t size) throw (std::bad_alloc)
{
   return malloc(size);
}

void* operator new[](std::size_t size) throw (std::bad_alloc)
{
   return malloc(size);
}

void operator delete(void* mem) throw()
{
   fprintf(stderr,"operator delete: %p\n",mem);
   free(mem);
}

void operator delete[](void* mem) throw()
{
   fprintf(stderr,"operator delete[]: %p\n",mem);
   free(mem);
}

void* operator new(std::size_t size, const std::nothrow_t&) throw()
{
   return malloc(size);
}

void* operator new[](std::size_t size, const std::nothrow_t&) throw()
{
   return malloc(size);
}

void operator delete(void* mem, const std::nothrow_t&) throw()
{
   fprintf(stderr,"operator delete: %p\n",mem);
   free(mem);
}

void operator delete[](void* mem, const std::nothrow_t&) throw()
{
   fprintf(stderr,"operator delete[]: %p\n",mem);
   free(mem);
}


#if 0
#include <log/liblog.h>

#define ENABLE_HEAP_MANAGEMENT

#ifdef ENABLE_HEAP_MANAGEMENT

#include <stdlib.h>
#include <iostream>
#include <map>
#include <string.h>
#include <stddef.h>

using namespace std;



struct STR_MEM_RECORD {
	int pointer;
	size_t size;
	std::string filenameNew;
	int lineNew;

};

std::map <int, STR_MEM_RECORD> memRecords;

void* operator new (size_t size, const char* filename, int line) {
    STR_MEM_RECORD memRecord;

	void* ptr = malloc(size);
    //LOGF_TRACE("NEW %d bytes   filename=%s  line=%d", size, filename, line);

    memRecord.pointer = (int)ptr;
    memRecord.size = size;
    memRecord.filenameNew = filename;
    memRecord.lineNew = line;
    memRecords[(int)ptr] = memRecord;

    return ptr;
}

void* operator new[] (size_t size, const char* filename, int line) {
    STR_MEM_RECORD memRecord;

	void* ptr = malloc(size);
    //LOGF_TRACE("NEW %d bytes   filename=%s  line=%d", size, filename, line);

    memRecord.pointer = (int)ptr;
    memRecord.size = size;
    memRecord.filenameNew = filename;
    memRecord.lineNew = line;
    memRecords[(int)ptr] = memRecord;

    return ptr;
}


void operator delete(void *data) {
	if (data==NULL) return;

	std::map <int, STR_MEM_RECORD>::iterator it;
	STR_MEM_RECORD* memRecord;

	it = memRecords.find((int)data);
	if(it!=memRecords.end()) {
		memRecords.erase(it);
	}

	free(data);
}

void operator delete[](void *data) {
	if (data==NULL) return;

	std::map <int, STR_MEM_RECORD>::iterator it;
	STR_MEM_RECORD* memRecord;

	it = memRecords.find((int)data);
	if(it!=memRecords.end()) {
		memRecords.erase(it);
	}

	free(data);
}

void listMemStatus() {
	std::map <int, STR_MEM_RECORD>::iterator it;
	STR_MEM_RECORD* memRecord;


	LOGF_TRACE("NON DEALLOCATED POINTERS = %d", memRecords.size());
	LOGF_TRACE("------------------------------------------------------------------------------------------------------ ");

	for(it = memRecords.begin(); it!=memRecords.end(); it++) {
		memRecord = &(*it).second;
		LOGF_TRACE("POINTER = %p     SIZE = %d     ALLOCATED IN = %s (line %d)", memRecord->pointer, memRecord->size, memRecord->filenameNew.c_str(), memRecord->lineNew);
	}
	LOGF_TRACE("------------------------------------------------------------------------------------------------------ ");
}

#endif

#endif

#endif
