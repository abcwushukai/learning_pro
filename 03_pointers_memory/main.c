/*
 * main.c - 指针与内存管理综合演示
 *
 * 演示 C 语言指针的核心概念和最佳实践
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ========== 函数声明 ==========
void demo_pointer_basics(void);     // 1. 指针基础
void demo_pointer_arithmetic(void); // 2. 指针运算
void demo_dynamic_memory(void);     // 3. 动态内存管理
void demo_memory_leak(void);        // 4. 内存泄漏
void demo_dangling_pointer(void);   // 5. 悬空指针
void demo_double_pointer(void);     // 6. 双指针
void demo_array_vs_pointer(void);   // 7. 数组与指针
void demo_const_pointer(void);      // 8. const 指针

// ========== 辅助函数 ==========
void print_section(const char *title)
{
    printf("\n========== %s ==========\n\n", title);
}

// ========== 主函数 ==========
int main()
{
    printf("╔════════════════════════════════════════════╗\n");
    printf("║    C 语言指针与内存管理实战演示            ║\n");
    printf("╚════════════════════════════════════════════╝\n");

    demo_pointer_basics();
    demo_pointer_arithmetic();
    demo_dynamic_memory();
    demo_array_vs_pointer();
    demo_const_pointer();
    demo_double_pointer();

    // 危险操作演示（仅供学习）
    print_section("⚠️  危险操作演示（仅供学习）");
    printf("以下演示内存泄漏和悬空指针问题...\n");
    // demo_memory_leak();        // 取消注释会导致内存泄漏
    // demo_dangling_pointer();   // 取消注释会导致未定义行为

    printf("\n╔════════════════════════════════════════════╗\n");
    printf("║           演示完成！                       ║\n");
    printf("╚════════════════════════════════════════════╝\n");

    return 0;
}

// ========== 1. 指针基础 ==========
void demo_pointer_basics(void)
{
    print_section("1. 指针基础：地址与解引用");

    int num = 42;    // 普通变量
    int *ptr = &num; // 指针变量，存储 num 的地址

    printf("变量 num 的值：%d\n", num);            //  ✅  可以通过指针访问变量
    printf("变量 num 的地址：%p\n", (void *)&num); // ✅ 可以通过指针访问变量地址
    printf("\n");

    printf("指针 ptr 存储的地址：%p\n", (void *)ptr);      // ✅ 可以通过指针访问变量地址
    printf("通过指针访问值（解引用）：*ptr = %d\n", *ptr); // ✅ 通过指针访问变量值
    printf("\n");

    // 通过指针修改变量
    *ptr = 100;
    printf("修改后：*ptr = %d, num = %d\n", *ptr, num);
    printf("✅ 结论：指针和原变量指向同一内存！\n");
}

// ========== 2. 指针运算 ==========
void demo_pointer_arithmetic(void)
{
    print_section("2. 指针运算：数组遍历");

    int arr[] = {10, 20, 30, 40, 50};
    int *p = arr; // 数组名退化为指针

    printf("使用指针遍历数组：\n");
    for (int i = 0; i < 5; i++)
    {
        printf("  *(p + %d) = %d  (地址：%p)\n",
               i, *(p + i), (void *)(p + i));
    }

    printf("\n指针递增遍历：\n");
    for (int *ptr = arr; ptr < arr + 5; ptr++)
    {
        printf("  *ptr = %d\n", *ptr);
    }

    printf("\n✅ 关键点：指针 +1 实际移动 sizeof(int) 字节\n"); // ⚠️  注意：sizeof(int) 可能是 4 或 8 字节
}

// ========== 3. 动态内存分配 ==========
void demo_dynamic_memory(void)
{
    print_section("3. 动态内存：malloc/calloc/realloc/free");

    // malloc：分配未初始化的内存
    int *arr1 = (int *)malloc(5 * sizeof(int)); // 申请 5 个 int 类型内存
    if (arr1 == NULL)
    {
        fprintf(stderr, "❌ malloc 失败！\n");
        return;
    }

    printf("malloc 分配的数组（未初始化）：");
    for (int i = 0; i < 5; i++)
    {
        arr1[i] = i * 10;
        printf("%d ", arr1[i]);
    }
    printf("\n\n");

    // calloc：分配并清零
    int *arr2 = (int *)calloc(5, sizeof(int));
    if (arr2 == NULL)
    {
        free(arr1);
        fprintf(stderr, "❌ calloc 失败！\n");
        return;
    }

    printf("calloc 分配的数组（自动清零）：");
    for (int i = 0; i < 5; i++)
    {
        printf("%d ", arr2[i]);
    }
    printf("\n\n");

    // realloc：重新调整大小
    arr1 = (int *)realloc(arr1, 10 * sizeof(int));
    if (arr1 == NULL)
    {
        free(arr2);
        fprintf(stderr, "❌ realloc 失败！\n");
        return;
    }

    for (int i = 5; i < 10; i++)
    {
        arr1[i] = i * 10;
    }

    printf("realloc 扩展后的数组：");
    for (int i = 0; i < 10; i++)
    {
        printf("%d ", arr1[i]);
    }
    printf("\n\n");

    // 释放内存
    free(arr1);
    free(arr2);
    printf("✅ 内存已正确释放\n");
}

// ========== 4. 数组 vs 指针 ==========
void demo_array_vs_pointer(void)
{
    print_section("4. 数组 vs 指针：关键区别");

    char str1[] = "Hello"; // 数组：可修改
    char *str2 = "World";  // 指针：指向字符串字面量（只读）

    printf("数组：char str1[] = \"Hello\"\n");
    printf("  sizeof(str1) = %zu（包含 \\0）\n", sizeof(str1));
    str1[0] = 'h'; // ✅ 可修改
    printf("  修改后：%s\n\n", str1);

    printf("指针：char* str2 = \"World\"\n");
    printf("  sizeof(str2) = %zu（指针大小）\n", sizeof(str2));
    // str2[0] = 'w';           // ❌ 未定义行为！字符串字面量在只读内存区

    printf("\n⚠️  关键区别：\n");
    printf("  - 数组名是常量指针（不可改变指向）\n");
    printf("  - 字符串字面量在只读内存区\n");
}

// ========== 5. const 与指针 ==========
void demo_const_pointer(void)
{
    print_section("5. const 指针：4 种组合");

    int a = 10, b = 20;

    // 1. 指向常量的指针
    const int *p1 = &a;
    printf("1. const int* p1 = &a;\n");
    printf("   *p1 = %d  (不能通过 p1 修改值)\n", *p1);
    // *p1 = 15;  // ❌ 错误
    p1 = &b; // ✅ 可以改变指向
    printf("   p1 = &b;  ✅ 可以改变指向\n\n");

    // 2. 常量指针
    int *const p2 = &a;
    printf("2. int* const p2 = &a;\n");
    printf("   *p2 = %d\n", *p2);
    *p2 = 15; // ✅ 可以修改值
    // p2 = &b;   // ❌ 错误：不能改变指向
    printf("   *p2 = 15; ✅ 可以修改值\n\n");

    // 3. 指向常量的常量指针
    const int *const p3 = &a;
    printf("3. const int* const p3 = &a;\n");
    printf("   *p3 = %d  (既不能改变指向，也不能修改值)\n\n", *p3);

    // 4. 普通指针
    int *p4 = &a;
    printf("4. int* p4 = &a;\n");
    printf("   *p4 = %d  (可以改变指向和值)\n", *p4);
}

// ========== 6. 二级指针 ==========
void demo_double_pointer(void)
{
    print_section("6. 二级指针：指针的指针");

    int num = 42;
    int *ptr = &num;   // 一级指针
    int **pptr = &ptr; // 二级指针

    printf("变量 num = %d  (地址：%p)\n", num, (void *)&num);
    printf("指针 ptr 指向 num  (ptr = %p)\n", (void *)ptr);
    printf("二级指针 pptr 指向 ptr  (pptr = %p)\n\n", (void *)pptr);

    printf("访问值的三种方式：\n");
    printf("  num = %d\n", num);
    printf("  *ptr = %d\n", *ptr);
    printf("  **pptr = %d\n", **pptr);

    // 通过二级指针修改值
    **pptr = 100;
    printf("\n修改后（**pptr = 100）：\n");
    printf("  num = %d, *ptr = %d, **pptr = %d\n", num, *ptr, **pptr);

    printf("\n✅ 应用场景：函数内部修改指针本身\n");
}

// ========== 7. 内存泄漏演示（危险！）==========
void demo_memory_leak(void)
{
    print_section("⚠️  内存泄漏演示");

    int *leak = (int *)malloc(1000 * sizeof(int));
    printf("分配了 %zu 字节内存\n", 1000 * sizeof(int));

    // 忘记 free(leak);  ❌ 内存泄漏！
    printf("❌ 警告：内存未释放，造成内存泄漏！\n");
}

// ========== 8. 悬空指针演示（危险！）==========
void demo_dangling_pointer(void)
{
    print_section("⚠️  悬空指针演示");

    int *p = (int *)malloc(sizeof(int));
    *p = 42;
    printf("分配内存并赋值：*p = %d\n", *p);

    free(p);
    printf("释放内存后...\n");

    // printf("访问已释放的内存：*p = %d\n", *p);  // ❌ 未定义行为！
    printf("❌ 警告：p 现在是悬空指针，访问它会导致未定义行为！\n");

    // 最佳实践：释放后立即置空
    p = NULL;
    printf("✅ 最佳实践：free 后立即 p = NULL\n");
}
