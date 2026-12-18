#include <stdio.h>
#include <FreeRTOS.h>
#include <semphr.h>
#include <pico/stdlib.h>
#include "threads_functions.h"

int doLoop(int* _count, SemaphoreHandle_t* _semaphore, char* name){
    if (xSemaphoreTake(semaphore, (TickType_t) 10) == pdFALSE){
        return pdFALSE;
    } 
    incrementCount(&_count);
	printCount(name, &_count);
    xSemaphoreGive(_semaphore);
    return pdTRUE;
}

void deadlock(SemaphoreHandle_t* semaphoreA, SemaphoreHandle_t* semaphoreB){
    xSemaphoreTake(*semaphoreA, (TickType_t) 100);
    vTaskDelay(100);
    xSemaphoreTake(*semaphoreB, (TickType_t) 100);
    vTaskDelay(100);
    xSemaphoreGive(*semaphoreB);
    xSemaphoreGive(*semaphoreA);
}

int orphan(SemaphoreHandle_t* semaphore, TickType_t timeout, int* count){
    if(xSemaphoreTake(*semaphore, timeout) == pdFALSE){
        return pdFALSE;
    }
    (*count)++;
    if((*count) % 2){
        return 0;
    }
    xSemaphoreGive(*semaphore);
    return pdTRUE;
}

int incrementCount(int* _count){
    (*_count)++;
    return count;
}

void printCount(char* threadName, int* _count){
    printf("hello world from %s! Count %d\n", threadName, *_count);
}

int toggleOn(int* on){
    (*on) = !(*on);
    return on;
}