
#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>

#define POOL_SIZE 4
#define BLOCK_SIZE 16

typedef struct
{
    bool in_use;
    unsigned char data[BLOCK_SIZE];

} memory_block_t;

typedef struct
{
    memory_block_t blocks[POOL_SIZE];

} memory_pool_t;

unsigned char *pool_allocate(memory_pool_t *pool)
{
    if (pool == NULL)
    {
        return NULL;
    }

    for (size_t index = 0; index < POOL_SIZE; index++)
    {
        if (!pool->blocks[index].in_use)
        {
            pool->blocks[index].in_use = true;

            return pool->blocks[index].data;
        }
    }

    return NULL;
}

bool pool_release(memory_pool_t *pool, unsigned char *buffer)
{
    if (pool == NULL || buffer == NULL)
    {
        return false;
    }

    for (size_t index = 0; index < POOL_SIZE; index++)
    {
        if (pool->blocks[index].data == buffer &&
            pool->blocks[index].in_use)
        {
            pool->blocks[index].in_use = false;

            return true;
        }
    }

    return false;
}

int main(void)
{
    memory_pool_t pool = {0};

    printf("ALLOCATING MEMORY BLOCKS\n");

    unsigned char *buffer1 = pool_allocate(&pool);
    unsigned char *buffer2 = pool_allocate(&pool);
    unsigned char *buffer3 = pool_allocate(&pool);

    if (buffer1 == NULL || buffer2 == NULL || buffer3 == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    snprintf((char *)buffer1, BLOCK_SIZE, "Sensor 1");
    snprintf((char *)buffer2, BLOCK_SIZE, "Sensor 2");
    snprintf((char *)buffer3, BLOCK_SIZE, "Sensor 3");

    printf("Block 1: %s\n", buffer1);
    printf("Block 2: %s\n", buffer2);
    printf("Block 3: %s\n", buffer3);

    printf("\nRELEASING BLOCK 2\n");

    if (pool_release(&pool, buffer2))
    {
        printf("Block 2 released successfully.\n");
        buffer2 = NULL;
    }

    printf("\nALLOCATING ANOTHER BLOCK\n");

    unsigned char *buffer4 = pool_allocate(&pool);

    if (buffer4 == NULL)
    {
        printf("No available memory block.\n");
        return 1;
    }

    snprintf((char *)buffer4, BLOCK_SIZE, "Sensor 4");

    printf("New block: %s\n", buffer4);

    printf("\nTESTING POOL EXHAUSTION\n");

    unsigned char *buffer5 = pool_allocate(&pool);

    if (buffer5 == NULL)
    {
        printf("Unexpected allocation failure.\n");
        return 1;
    }

    printf("Buffer 5 allocated successfully.\n");

    unsigned char *buffer6 = pool_allocate(&pool);

    if (buffer6 == NULL)
    {
        printf("Pool exhausted: no available blocks.\n");
    }
    else
    {
        printf("Unexpected allocation success.\n");
    }

    printf("\nRELEASING ALL BLOCKS\n");

    pool_release(&pool, buffer1);
    pool_release(&pool, buffer3);
    pool_release(&pool, buffer4);
    pool_release(&pool, buffer5);

    buffer1 = NULL;
    buffer3 = NULL;
    buffer4 = NULL;
    buffer5 = NULL;

    printf("All allocated blocks released.\n");

    return 0;
}
