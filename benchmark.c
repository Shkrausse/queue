#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "queue.h"
#include "benchmark.h"

#define N_ITEMS   20000
#define N_PEEKS   5000

/* ---- Helper functions for ints ---- */
static int compare_ints(void *a, void *b) { return *(int*)a - *(int*)b; }
static void print_int(void *data) { printf("%d", *(int*)data); }

/* ---- Helper functions for strings ---- */
static int compare_strs(void *a, void *b) { return strcmp((char*)a, (char*)b); }
static void print_str(void *data) { printf("%s", (char*)data); }

static double elapsed_ms(clock_t start, clock_t end) {
    return (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
}

void run_int_queue(void) {
    Queue *q = queue_create(compare_ints, print_int);
    if (!q) {
        fprintf(stderr, "run_int_queue: queue_create failed (out of memory)\n");
        return;
    }
    clock_t t0, t1;
    void *data;
    int errors = 0;

    printf("\n--- Int Queue Benchmark (N=%d) ---\n", N_ITEMS);

    /* Enqueue */
    t0 = clock();
    for (int i = 0; i < N_ITEMS; i++) {
        int *ptr = malloc(sizeof(int));
        if (!ptr) { errors++; continue; }
        *ptr = rand() % 1000000;
        if (enqueue(q, ptr) != QUEUE_SUCCESS) { free(ptr); errors++; }
    }
    t1 = clock();
    printf("Enqueue %d items:   %8.2f ms  (%.0f ops/sec)\n",
           N_ITEMS, elapsed_ms(t0, t1), N_ITEMS / (elapsed_ms(t0, t1) / 1000.0 + 1e-9));

    /* Peek */
    t0 = clock();
    for (int i = 0; i < N_PEEKS; i++) peek(q);
    t1 = clock();
    printf("Peek x%-11d: %8.2f ms\n", N_PEEKS, elapsed_ms(t0, t1));

    /* Length */
    printf("Length after enqueue: %zu\n", get_length(q));

    /* Sort */
    t0 = clock();
    sort_queue(q);
    t1 = clock();
    printf("Sort %d items:      %8.2f ms\n", N_ITEMS, elapsed_ms(t0, t1));

    /* Verify sorted order via front-to-back walk (dequeue) */
    t0 = clock();
    int prev = -1, first = 1;
    int dequeued = 0;
    while (dequeue(q, &data) == QUEUE_SUCCESS) {
        int val = *(int*)data;
        if (!first && val < prev) errors++;
        prev = val;
        first = 0;
        free(data);
        dequeued++;
    }
    t1 = clock();
    printf("Dequeue+verify all: %8.2f ms  (%d items, %d errors)\n",
           elapsed_ms(t0, t1), dequeued, errors);

    printf("Result: %s\n", errors == 0 ? "PASS" : "FAIL");
    destroy_queue(q, free);
}

void run_str_queue(void) {
    Queue *q = queue_create(compare_strs, print_str);
    if (!q) {
        fprintf(stderr, "run_str_queue: queue_create failed (out of memory)\n");
        return;
    }
    clock_t t0, t1;
    void *data;
    int errors = 0;
    char buf[16];

    printf("\n--- String Queue Benchmark (N=%d) ---\n", N_ITEMS);

    /* Enqueue */
    t0 = clock();
    for (int i = 0; i < N_ITEMS; i++) {
        snprintf(buf, sizeof(buf), "s%07d", rand() % 1000000);
        char *ptr = malloc(strlen(buf) + 1);
        if (!ptr) { errors++; continue; }
        strcpy(ptr, buf);
        if (enqueue(q, ptr) != QUEUE_SUCCESS) { free(ptr); errors++; }
    }
    t1 = clock();
    printf("Enqueue %d items:   %8.2f ms  (%.0f ops/sec)\n",
           N_ITEMS, elapsed_ms(t0, t1), N_ITEMS / (elapsed_ms(t0, t1) / 1000.0 + 1e-9));

    /* Peek */
    t0 = clock();
    for (int i = 0; i < N_PEEKS; i++) peek(q);
    t1 = clock();
    printf("Peek x%-11d: %8.2f ms\n", N_PEEKS, elapsed_ms(t0, t1));

    /* Length */
    printf("Length after enqueue: %zu\n", get_length(q));

    // Sort
    t0 = clock();
    sort_queue(q);
    t1 = clock();
    printf("Sort %d items:      %8.2f ms\n", N_ITEMS, elapsed_ms(t0, t1));

    /* Verify sorted order via front-to-back walk (dequeue) */
    t0 = clock();
    char prev[16] = "";
    int first = 1, dequeued = 0;
    while (dequeue(q, &data) == QUEUE_SUCCESS) {
        char *val = (char*)data;
        if (!first && strcmp(val, prev) < 0) errors++;
        strncpy(prev, val, sizeof(prev) - 1);
        prev[sizeof(prev) - 1] = '\0';
        first = 0;
        free(data);
        dequeued++;
    }
    t1 = clock();
    printf("Dequeue+verify all: %8.2f ms  (%d items, %d errors)\n",
           elapsed_ms(t0, t1), dequeued, errors);

    printf("Result: %s\n", errors == 0 ? "PASS" : "FAIL");
    destroy_queue(q, free);
}
