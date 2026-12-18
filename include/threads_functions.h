#ifndef THREADS_FUNCTIONS_H
#define THREADS_FUNCTIONS_H

#include <FreeRTOS.h>
#include <semphr.h>

int doLoop(int* _count, SemaphoreHandle_t* _semaphore, char* name);

void deadlock(SemaphoreHandle_t* semaphoreA, SemaphoreHandle_t* semaphoreB);

int orphan(SemaphoreHandle_t* semaphore, TickType_t timeout, int* count);

int incrementCount(int* _count);

int printCount(char* threadName, int* _count);
int toggleOn(int* on);

#endif