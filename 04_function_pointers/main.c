/*
 * main.c - 函数指针基础演示
 *
 * 演示函数指针的声明、赋值和调用
 */

#include <stdio.h>
#include <stdlib.h>

// ===== 1. 基本数学运算函数 =====
int add(int a, int b)
{
    return a + b;
}

int subtract(int a, int b)
{
    return a - b;
}

int multiply(int a, int b)
{
    return a * b;
}

int divide_op(int a, int b)
{
    return b != 0 ? a / b : 0;
}

// ===== 2. 使用 typedef 简化函数指针 =====
typedef int (*BinaryOperation)(int, int);

// ===== 3. 高阶函数：接受函数指针作为参数 =====
int apply_operation(int a, int b, BinaryOperation op)
{
    printf("  执行运算: %d ? %d = ", a, b);
    int result = op(a, b);
    printf("%d\n", result);
    return result;
}

// ===== 4. 返回函数指针 =====
BinaryOperation get_operation(char op_char)
{
    switch (op_char)
    {
    case '+':
        return add;
    case '-':
        return subtract;
    case '*':
        return multiply;
    case '/':
        return divide_op;
    default:
        return NULL;
    }
}

// ===== 5. 函数指针数组 =====
void demo_function_pointer_array()
{
    printf("\n========== 函数指针数组演示 ==========\n");

    BinaryOperation operations[] = {add, subtract, multiply, divide_op};
    const char *op_symbols[] = {"+", "-", "*", "/"};

    int a = 20, b = 5;

    for (int i = 0; i < 4; i++)
    {
        printf("%d %s %d = %d\n", a, op_symbols[i], b, operations[i](a, b));
    }
}

// ===== 6. 通用排序演示 =====
int compare_int_asc(const void *a, const void *b) // 比较函数
{
    return (*(int *)a - *(int *)b);
}

int compare_int_desc(const void *a, const void *b) // 降序比较函数
{
    return (*(int *)b - *(int *)a);
}

void print_array(const char *label, int *arr, int size) // 打印数组
{
    printf("%s: [", label);
    for (int i = 0; i < size; i++)
    {
        printf("%d%s", arr[i], i < size - 1 ? ", " : "");
    }
    printf("]\n");
}

void demo_qsort()
{
    printf("\n========== qsort 排序演示 ==========\n");

    int arr1[] = {5, 2, 9, 1, 7, 3, 8};
    int arr2[] = {5, 2, 9, 1, 7, 3, 8};
    int size = 7;

    print_array("原始数组", arr1, size);

    qsort(arr1, size, sizeof(int), compare_int_asc);
    print_array("升序排序", arr1, size);

    qsort(arr2, size, sizeof(int), compare_int_desc);
    print_array("降序排序", arr2, size);
}

// ===== 7. 计算器程序 =====
void calculator_demo() // 计算器程序
{
    printf("\n========== 简单计算器演示 ==========\n");

    int a = 15, b = 4;
    char operators[] = {'+', '-', '*', '/'};

    for (int i = 0; i < 4; i++)
    {
        BinaryOperation op = get_operation(operators[i]);
        if (op != NULL)
        {
            printf("%d %c %d = %d\n", a, operators[i], b, op(a, b));
        }
    }
}

// ===== 8. 函数指针作为结构体成员 =====
typedef struct
{
    const char *name;
    BinaryOperation operation;
} NamedOperation;

void demo_struct_with_function_pointer()
{
    printf("\n========== 结构体中的函数指针 ==========\n");

    NamedOperation operations[] = {
        {"加法", add},
        {"减法", subtract},
        {"乘法", multiply},
        {"除法", divide_op}};

    int a = 24, b = 6;

    for (int i = 0; i < 4; i++)
    {
        printf("%s: %d ? %d = %d\n",
               operations[i].name, a, b,
               operations[i].operation(a, b));
    }
}

// ===== 9. 函数指针的不同调用方式 =====
void demo_different_call_styles()
{
    printf("\n========== 函数指针的不同调用方式 ==========\n");

    BinaryOperation op = add;
    int a = 10, b = 5;

    // 方式1：直接调用（推荐）
    printf("方式1 - 直接调用: %d\n", op(a, b));

    // 方式2：显式解引用
    printf("方式2 - 显式解引用: %d\n", (*op)(a, b));

    // 方式3：多重解引用（仍然有效！）
    printf("方式3 - 多重解引用: %d\n", (**op)(a, b));

    printf("\n提示：三种方式完全等价，推荐使用方式1\n");
}

// ===== 主函数 =====
int main()
{
    printf("========== C 语言函数指针完全指南 ==========\n");

    // 1. 基本用法
    printf("\n========== 1. 函数指针基本用法 ==========\n");
    BinaryOperation op = add;
    printf("使用函数指针调用 add(10, 5): %d\n", op(10, 5));

    op = multiply;
    printf("切换到 multiply(10, 5): %d\n", op(10, 5));

    // 2. 作为参数传递
    printf("\n========== 2. 函数指针作为参数 ==========\n");
    apply_operation(15, 7, add);
    apply_operation(15, 7, subtract);
    apply_operation(15, 7, multiply);

    // 3. 函数指针数组
    demo_function_pointer_array();

    // 4. 通用排序
    demo_qsort();

    // 5. 计算器
    calculator_demo();

    // 6. 结构体中的函数指针
    demo_struct_with_function_pointer();

    // 7. 不同调用方式
    demo_different_call_styles();

    printf("\n========== 程序结束 ==========\n");
    return 0;
}
