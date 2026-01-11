/*
 * memory_utils.h - 内存管理实用工具
 *
 * 演示安全的内存管理模式和智能指针概念
 */

#ifndef MEMORY_UTILS_H
#define MEMORY_UTILS_H

#include <stddef.h>

// ========== 安全内存分配宏 ==========

/**
 * 安全的 malloc 封装
 * 失败时打印错误信息并返回 NULL
 */
#define SAFE_MALLOC(ptr, size) \
    do { \
        (ptr) = malloc(size); \
        if ((ptr) == NULL) { \
            fprintf(stderr, "❌ malloc 失败：%s:%d\n", __FILE__, __LINE__); \
        } \
    } while(0)

/**
 * 安全的 free 封装
 * 释放后自动置空指针
 */
#define SAFE_FREE(ptr) \
    do { \
        free(ptr); \
        (ptr) = NULL; \
    } while(0)

// ========== 智能指针（引用计数）==========

/**
 * 引用计数智能指针结构
 * 当引用计数归零时自动释放内存
 */
typedef struct SmartPtr SmartPtr;

/**
 * 创建智能指针
 * @param data 要管理的数据指针
 * @param size 数据大小
 * @return SmartPtr 对象
 */
SmartPtr* SmartPtr_create(void* data, size_t size);

/**
 * 增加引用计数（共享所有权）
 * @param sp 智能指针
 * @return 新的智能指针引用
 */
SmartPtr* SmartPtr_retain(SmartPtr* sp);

/**
 * 减少引用计数（释放所有权）
 * 当引用计数归零时自动释放内存
 * @param sp 智能指针
 */
void SmartPtr_release(SmartPtr* sp);

/**
 * 获取数据指针
 * @param sp 智能指针
 * @return 数据指针
 */
void* SmartPtr_getData(SmartPtr* sp);

/**
 * 获取当前引用计数
 * @param sp 智能指针
 * @return 引用计数
 */
int SmartPtr_getRefCount(SmartPtr* sp);

// ========== 动态数组 ==========

/**
 * 可自动扩容的动态数组
 */
typedef struct DynamicArray DynamicArray;

/**
 * 创建动态数组
 * @param initial_capacity 初始容量
 * @return DynamicArray 对象
 */
DynamicArray* DynamicArray_create(size_t initial_capacity);

/**
 * 添加元素
 * @param arr 动态数组
 * @param value 要添加的值
 */
void DynamicArray_push(DynamicArray* arr, int value);

/**
 * 获取元素
 * @param arr 动态数组
 * @param index 索引
 * @return 元素值
 */
int DynamicArray_get(DynamicArray* arr, size_t index);

/**
 * 获取当前大小
 */
size_t DynamicArray_size(DynamicArray* arr);

/**
 * 获取容量
 */
size_t DynamicArray_capacity(DynamicArray* arr);

/**
 * 销毁动态数组
 */
void DynamicArray_destroy(DynamicArray* arr);

// ========== 内存池 ==========

/**
 * 简单的内存池实现
 * 减少频繁 malloc/free 的开销
 */
typedef struct MemoryPool MemoryPool;

/**
 * 创建内存池
 * @param block_size 每个块的大小
 * @param block_count 预分配块数
 * @return MemoryPool 对象
 */
MemoryPool* MemoryPool_create(size_t block_size, size_t block_count);

/**
 * 从内存池分配内存
 * @param pool 内存池
 * @return 内存块指针
 */
void* MemoryPool_alloc(MemoryPool* pool);

/**
 * 归还内存到池中
 * @param pool 内存池
 * @param ptr 内存块指针
 */
void MemoryPool_free(MemoryPool* pool, void* ptr);

/**
 * 销毁内存池
 */
void MemoryPool_destroy(MemoryPool* pool);

#endif // MEMORY_UTILS_H
