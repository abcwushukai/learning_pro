/*
 * memory_utils.c - 内存管理实用工具实现
 */

#include "memory_utils.h" // 引入头文件
#include <stdio.h>        // 引入标准库头文件
#include <stdlib.h>       // 引入标准库头文件
#include <string.h>       // 引入字符串处理库头文件

// ========== 智能指针实现 ==========

struct SmartPtr
{
    void *data;     // 管理的数据
    size_t size;    // 数据大小
    int *ref_count; // 引用计数（动态分配）
};

SmartPtr *SmartPtr_create(void *data, size_t size)
{
    SmartPtr *sp = (SmartPtr *)malloc(sizeof(SmartPtr)); // 申请内存
    if (sp == NULL)                                      // 申请内存失败
    {
        return NULL;
    }

    sp->data = data;                            // 保存数据
    sp->size = size;                            // 保存数据大小
    sp->ref_count = (int *)malloc(sizeof(int)); // 申请引用计数

    if (sp->ref_count == NULL) // 申请引用计数失败
    {
        free(sp);
        return NULL;
    }

    *(sp->ref_count) = 1; // 初始引用计数为 1
    printf("[SmartPtr] 创建智能指针，引用计数 = 1\n");

    return sp;
}

SmartPtr *SmartPtr_retain(SmartPtr *sp) // 引用计数加一
{
    if (sp == NULL)
    {
        return NULL;
    }

    (*(sp->ref_count))++;
    printf("[SmartPtr] 引用计数增加 -> %d\n", *(sp->ref_count));

    return sp;
}

void SmartPtr_release(SmartPtr *sp) //  引用计数减一
{
    if (sp == NULL)
    {
        return;
    }

    (*(sp->ref_count))--;
    printf("[SmartPtr] 引用计数减少 -> %d\n", *(sp->ref_count));

    if (*(sp->ref_count) == 0)
    {
        printf("[SmartPtr] 引用计数归零，释放内存\n");
        free(sp->data);
        free(sp->ref_count);
        free(sp);
    }
}

void *SmartPtr_getData(SmartPtr *sp) // 获取数据
{
    return sp ? sp->data : NULL; // 返回数据
}

int SmartPtr_getRefCount(SmartPtr *sp) // 获取引用计数
{
    return sp ? *(sp->ref_count) : 0; // 返回引用计数
}

// ========== 动态数组实现 ==========

struct DynamicArray
{
    int *data;       // 数据存储
    size_t size;     // 当前元素数量
    size_t capacity; // 容量
};

DynamicArray *DynamicArray_create(size_t initial_capacity)
{
    DynamicArray *arr = (DynamicArray *)malloc(sizeof(DynamicArray)); // 申请内存
    if (arr == NULL)
    {
        return NULL;
    }

    arr->data = (int *)malloc(initial_capacity * sizeof(int)); // 申请内存
    if (arr->data == NULL)
    {
        free(arr);
        return NULL;
    }

    arr->size = 0;
    arr->capacity = initial_capacity;

    printf("[DynamicArray] 创建动态数组，容量 = %zu\n", initial_capacity); // 输出提示
    return arr;
}

void DynamicArray_push(DynamicArray *arr, int value) //     添加元素
{
    if (arr == NULL)
    {
        return;
    }

    // 容量不足时扩容（2 倍）
    if (arr->size >= arr->capacity)
    {
        size_t new_capacity = arr->capacity * 2;
        int *new_data = (int *)realloc(arr->data, new_capacity * sizeof(int));

        if (new_data == NULL)
        {
            fprintf(stderr, "❌ 扩容失败！\n");
            return;
        }

        arr->data = new_data;
        arr->capacity = new_capacity;
        printf("[DynamicArray] 扩容：%zu -> %zu\n",
               arr->capacity / 2, arr->capacity);
    }

    arr->data[arr->size++] = value;
}

int DynamicArray_get(DynamicArray *arr, size_t index) // 获取元素
{
    if (arr == NULL || index >= arr->size)
    {
        fprintf(stderr, "❌ 索引越界！\n");
        return 0;
    }

    return arr->data[index];
}

size_t DynamicArray_size(DynamicArray *arr) // 获取元素数量
{
    return arr ? arr->size : 0;
}

size_t DynamicArray_capacity(DynamicArray *arr) // 获取容量
{
    return arr ? arr->capacity : 0;
}

void DynamicArray_destroy(DynamicArray *arr) // 销毁动态数组
{
    if (arr == NULL)
    {
        return;
    }

    free(arr->data);
    free(arr);
    printf("[DynamicArray] 已销毁\n");
}

// ========== 内存池实现 ==========

typedef struct Block
{
    struct Block *next; // 链表指针
} Block;

struct MemoryPool
{
    Block *free_list;   // 空闲块链表
    size_t block_size;  // 每块大小
    size_t block_count; // 总块数
    void *memory;       // 预分配的内存
};

MemoryPool *MemoryPool_create(size_t block_size, size_t block_count) // 创建内存池
{
    MemoryPool *pool = (MemoryPool *)malloc(sizeof(MemoryPool));
    if (pool == NULL)
    {
        return NULL;
    }

    // 确保块大小至少能容纳指针
    if (block_size < sizeof(Block))
    {
        block_size = sizeof(Block);
    }

    // 预分配内存
    pool->memory = malloc(block_size * block_count);
    if (pool->memory == NULL)
    {
        free(pool);
        return NULL;
    }

    pool->block_size = block_size;
    pool->block_count = block_count;
    pool->free_list = NULL;

    // 初始化空闲链表
    for (size_t i = 0; i < block_count; i++)
    {
        Block *block = (Block *)((char *)pool->memory + i * block_size); // 获取第 i 个块
        block->next = pool->free_list;                                   // 链接到下一个块
        pool->free_list = block;                                         // 设置当前块为下一个块
    }

    printf("[MemoryPool] 创建内存池：%zu 块 x %zu 字节\n",
           block_count, block_size); // 输出提示

    return pool;
}

void *MemoryPool_alloc(MemoryPool *pool) // 分配内存
{
    if (pool == NULL || pool->free_list == NULL)
    {
        fprintf(stderr, "❌ 内存池耗尽！\n");
        return NULL;
    }

    // 从空闲链表头部取出一块
    Block *block = pool->free_list; // 获取块
    pool->free_list = block->next;  // 删除该块

    return (void *)block;
}

void MemoryPool_free(MemoryPool *pool, void *ptr)
{
    if (pool == NULL || ptr == NULL)
    {
        return;
    }

    // 归还到空闲链表头部
    Block *block = (Block *)ptr;
    block->next = pool->free_list;
    pool->free_list = block;
}

void MemoryPool_destroy(MemoryPool *pool)
{
    if (pool == NULL)
    {
        return;
    }

    free(pool->memory);
    free(pool);
    printf("[MemoryPool] 已销毁\n");
}
