#include <stdio.h>
#include <pico/stdlib.h>
#include <FreeRTOS.h>
#include <stdint.h>
#include <semphr.h>
#include <unity.h>
#include "unity_config.h"
#include "threads_functions.h"

void setUp(void) {

}

void tearDown(void) {}

void test_variable_assignment()
{
    int x = 1;
    TEST_ASSERT_TRUE_MESSAGE(x == 1,"Variable assignment failed.");
}

void test_multiplication(void)
{
    int x = 30;
    int y = 6;
    int z = x / y;
    TEST_ASSERT_TRUE_MESSAGE(z == 5, "Multiplication of two integers returned incorrect value.");
}

// Test threads_functions functionality
void test_incrementCount(){
    int count = 0;
    incrementCount(&count);
    TEST_ASSERT_TRUE_MESSAGE(cout == 1, "Incremented Count incorrect");
}

void test_printCount(){
    int count = 0;
    char* name = "name";
    printCount(name, &count);
    //TEST_ASSERT_TRUE(printCount(name, &count) == 0);
}

void test_toggleOn(){
    bool on = false;
    TEST_ASSERT_TRUE_MESSAGE(toggleOn(&on), "Toggle On incorrect");
}


// Test semaphore, thread functionality

void test_threadCount(){
    SemaphoreHandle_t semaphore = xSemaphoreCreateCounting(1, 1);
    int count = 0;
    int result = doLoop(&count, &semaphore, "test");
    TEST_ASSERT_EQUAL_INT(pdTRUE, result);
    TEST_ASSERT_EQUAL_INT(1, count);
}

void test_blocked(){
    SemaphoreHandle_t semaphore = xSemaphoreCreateCounting(1, 1);
    int count = 0;
    xSemaphoreTake(semaphore);
    int result = doLoop(&count, &semaphore, "test");
    TEST_ASSERT_EQUAL_INT(pdFALSE, result);
    TEST_ASSERT_EQUAL_INT(0, count);
}

void test_multipleThreads(){
    SemaphoreHandle_t semaphore = xSemaphoreCreateCounting(1, 1);
    int count = 0;
    int result = doLoop(&count, &semaphore, "test1");
    TEST_ASSERT_EQUAL_INT(pdTRUE, result);
    TEST_ASSERT_EQUAL_INT(1, count);
    result = doLoop(&count, &semaphore, "test2");
    TEST_ASSERT_EQUAL_INT(pdTRUE, result);
    TEST_ASSERT_EQUAL_INT(2, count);
}

void test_deadlock(){
    SemaphoreHandle_t semaphoreA = xSemaphoreCreateCounting(1, 1);
    SemaphoreHandle_t semaphoreB = xSemaphoreCreateCounting(1, 1);
    TaskHandle_t aThread, bThread;
    // TODO: create wrapper for deadlock with void* params for function pointer
    BaseType_t aStatus = xTaskCreate(
        deadlock(&semaphoreA, &semaphoreB), "ThreadA", 
        configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1UL, &aThread);
    BaseType_t bStatus = xTaskCreate(
        deadlock(&semaphoreB, &semaphoreA), "ThreadB", 
        configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1UL, &bThread);
    vTaskDelay(1000);   // wait a long time
    TEST_ASSERT_EQUAL_INT(0, uxSemaphoreGetCount(semaphoreA));
    TEST_ASSERT_EQUAL_INT(0, uxSemaphoreGetCount(semaphoreB));
    // kill threads
    vTaskDelete(aThread);
    vTaskDelete(bThread);
}

void test_orphaned(){
    SemaphoreHandle_t semaphore = xSemaphoreCreateCounting(1, 1);
    int count = 1;
    int result = orphan(&semaphore, 500, &count);
    TEST_ASSERT_EQUAL_INT(2, count);
    result = orphan(&semaphore, 500, &count);
    TEST_ASSERT_EQUAL_INT(2, count);
    TEST_ASSERT_EQUAL_INT(pdFALSE, result);
}

int main (void)
{
    stdio_init_all();
    sleep_ms(5000); // Give time for TTY to attach.
    printf("Start tests\n");
    UNITY_BEGIN();
    RUN_TEST(test_variable_assignment);
    RUN_TEST(test_multiplication);
    sleep_ms(5000);
    return UNITY_END();
}
