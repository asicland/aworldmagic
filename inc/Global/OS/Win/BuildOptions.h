#pragma once

#include <stdio.h>
#include <assert.h>

#define _EXE_TAR "C:/Windows/System32/tar.exe"

typedef unsigned long key_t;
typedef unsigned long sem_t;

#define shm_open(a, b, c) 0
#define ftruncate(fd, size) 

#define PROT_READ 0
#define PROT_WRITE 0
#define MAP_SHARED 0
static inline sem_t* sem_open(const char* name, int mode = 0, int flag = 0, int arg4 = 0) {
	return 0;
}

#define SEM_FAILED NULL


static inline void* mmap(void* a, int size, int mode, int shared, int fd, int flag)
{
	return NULL;
}

#define munmap(data, size)

#define MAP_FAILED NULL

#define sem_close(sem)
#define sem_unlink(name)

static inline void close(int fd) {

}

#define shm_unlink(name)
#define sem_wait(name)
#define sem_post(name)


#define AWM_SERVER_SOC_AWM 1
#define AWM_SERVER_SW02    2

#define AWM_SERVER   AWM_SERVER_SOC_AWM
//#define AWM_SERVER   AWM_SERVER_SW02

