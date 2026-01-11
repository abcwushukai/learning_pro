/*
 * advanced_demo.c - 高级内存管理技术演示
 *
 * 演示智能指针、动态数组和内存池的使用
 */

#include "memory_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ========== 辅助函数 ==========
void print_section(const char* title)
{
    printf("\n╔═══════════════════════════════════════════╗\n");
    printf("║ %s\n", title);
    printf("╚═══════════════════════════════════════════╝\n\n");
}

// ========== 智能指针演示 ==========
void demo_smart_pointer(void)
{
    print_section("智能指针：自动内存管理");

    // 创建一个动态分配的字符串
    char* str = (char*)malloc(20);
    strcpy(str, "Hello SmartPtr!");

    // 用智能指针管理
    SmartPtr* sp1 = SmartPtr_create(str, 20);
    printf("sp1 管理字符串：%s\n", (char*)SmartPtr_getData(sp1));

    // 创建第二个引用
    SmartPtr* sp2 = SmartPtr_retain(sp1);
    printf("sp2 共享所有权：%s\n", (char*)SmartPtr_getData(sp2));

    // 创建第三个引用
    SmartPtr* sp3 = SmartPtr_retain(sp1);
    printf("sp3 共享所有权：%s\n\n", (char*)SmartPtr_getData(sp3));

    // 释放引用（引用计数递减）
    printf("开始释放引用...\n");
    SmartPtr_release(sp1);
    SmartPtr_release(sp2);
    SmartPtr_release(sp3);  // 最后一次释放时自动回收内存

    printf("\n✅ 所有引用释放后，内存自动回收！\n");
}

// ========== 动态数组演示 ==========
void demo_dynamic_array(void)
{
    print_section("动态数组：自动扩容");

    DynamicArray* arr = DynamicArray_create(2);  // 初始容量只有 2

    printf("添加元素（触发自动扩容）：\n");
    for (int i = 0; i < 10; i++)
    {
        DynamicArray_push(arr, i * 10);
        printf("  添加 %d，大小 = %zu，容量 = %zu\n",
               i * 10,
               DynamicArray_size(arr),
               DynamicArray_capacity(arr));
    }

    printf("\n遍历数组：\n  [");
    for (size_t i = 0; i < DynamicArray_size(arr); i++)
    {
        printf("%d", DynamicArray_get(arr, i));
        if (i < DynamicArray_size(arr) - 1)
        {
            printf(", ");
        }
    }
    printf("]\n\n");

    DynamicArray_destroy(arr);
    printf("✅ 动态数组已销毁\n");
}

// ========== 内存池演示 ==========
void demo_memory_pool(void)
{
    print_section("内存池：高性能分配");

    // 创建内存池：10 个 64 字节的块
    MemoryPool* pool = MemoryPool_create(64, 10);

    printf("从内存池分配 5 个对象：\n");
    void* objects[5];

    for (int i = 0; i < 5; i++)
    {
        objects[i] = MemoryPool_alloc(pool);
        if (objects[i])
        {
            printf("  对象 %d 已分配：%p\n", i, objects[i]);

            // 使用内存（写入数据）
            sprintf((char*)objects[i], "Object %d", i);
        }
    }

    printf("\n归还对象到内存池：\n");
    for (int i = 0; i < 5; i++)
    {
        printf("  归还对象 %d：%s\n", i, (char*)objects[i]);
        MemoryPool_free(pool, objects[i]);
    }

    printf("\n再次分配（重用已归还的内存）：\n");
    void* obj = MemoryPool_alloc(pool);
    printf("  新对象：%p\n", obj);
    MemoryPool_free(pool, obj);

    MemoryPool_destroy(pool);
    printf("\n✅ 内存池已销毁\n");
}

// ========== 实战案例：二维数组动态分配 ==========
void demo_2d_array(void)
{
    print_section("实战：动态二维数组");

    int rows = 3, cols = 4;

    // 方法 1：连续内存分配（推荐）
    printf("方法 1：连续内存分配\n");
    int* matrix1 = (int*)malloc(rows * cols * sizeof(int));

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            matrix1[i * cols + j] = i * 10 + j;
        }
    }

    printf("矩阵内容：\n");
    for (int i = 0; i < rows; i++)
    {
        printf("  [ ");
        for (int j = 0; j < cols; j++)
        {
            printf("%2d ", matrix1[i * cols + j]);
        }
        printf("]\n");
    }

    free(matrix1);

    // 方法 2：指针数组
    printf("\n方法 2：指针数组\n");
    int** matrix2 = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++)
    {
        matrix2[i] = (int*)malloc(cols * sizeof(int));
        for (int j = 0; j < cols; j++)
        {
            matrix2[i][j] = i * 10 + j;
        }
    }

    printf("矩阵内容：\n");
    for (int i = 0; i < rows; i++)
    {
        printf("  [ ");
        for (int j = 0; j < cols; j++)
        {
            printf("%2d ", matrix2[i][j]);
        }
        printf("]\n");
    }

    // 释放时必须先释放行，再释放指针数组
    for (int i = 0; i < rows; i++)
    {
        free(matrix2[i]);
    }
    free(matrix2);

    printf("\n✅ 两种方法都可行，方法 1 更高效（缓存友好）\n");
}

// ========== 主函数 ==========
int main()
{
    printf("\n");
    printf("╔═══════════════════════════════════════════════════╗\n");
    printf("║         高级内存管理技术演示                      ║\n");
    printf("╚═══════════════════════════════════════════════════╝\n");

    demo_smart_pointer();
    demo_dynamic_array();
    demo_memory_pool();
    demo_2d_array();

    printf("\n");
    printf("╔═══════════════════════════════════════════════════╗\n");
    printf("║               演示完成！                          ║\n");
    printf("╚═══════════════════════════════════════════════════╝\n\n");

    return 0;
}
