#ifndef __RSN_LOCK_H__
#define __RSN_LOCK_H__

#include <pthread.h>

typedef pthread_mutex_t tRsnMutex;

static inline
void mutex_init(tRsnMutex *mutex)
{
	//*mutex = PTHREAD_MUTEX_INITIALIZER;
	pthread_mutex_init(mutex, NULL);
}

static inline
void mutex_destroy(tRsnMutex *mutex)
{
	pthread_mutex_destroy(mutex);
}

static inline
int mutex_lock(tRsnMutex *mutex)
{
	return pthread_mutex_lock(mutex);
}

static inline
int mutex_unlock(tRsnMutex *mutex)
{
	return pthread_mutex_unlock(mutex);
}

//EBUSY
static inline
int mutex_trylock(tRsnMutex *mutex)
{
	return pthread_mutex_trylock(mutex);
}
#endif


