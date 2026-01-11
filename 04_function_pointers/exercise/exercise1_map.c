/*
 * exercise1_map.c - 练习：实现通用 Map 函数
 *
 * 任务：实现一个通用的 map 函数，将一个函数应用到数组的每个元素上
 */

#include <stdio.h>

// TODO: 定义 MapFunction 类型
// typedef ...

// TODO: 实现 array_map 函数
// void array_map(int* arr, int size, MapFunction mapper) {
//     // 你的代码
// }

// TODO: 实现映射函数
int square(int x)
{
    // 返回 x 的平方
    return 0; // 替换为实际实现
}

int cube(int x)
{
    // 返回 x 的立方
    return 0; // 替换为实际实现
}

int negate(int x)
{
    // 返回 x 的负数
    return 0; // 替换为实际实现
}

int double_value(int x)
{
    // 返回 x 的两倍
    return 0; // 替换为实际实现
}

// 辅助函数：打印数组
void print_array(const char *label, int *arr, int size)
{
    printf("%s: [", label);
    for (int i = 0; i < size; i++)
    {
        printf("%d%s", arr[i], i < size - 1 ? ", " : "");
    }
    printf("]\n");
}

int main()
{
    printf("========== Map 函数练习 ==========\n\n");

    // 测试用例 1：平方
    int arr1[] = {1, 2, 3, 4, 5};
    int size1 = 5;
    print_array("原始数组", arr1, size1);
    // TODO: 调用 array_map(arr1, size1, square);
    // print_array("平方后", arr1, size1);

    // 测试用例 2：立方
    int arr2[] = {1, 2, 3};
    int size2 = 3;
    printf("\n");
    print_array("原始数组", arr2, size2);
    // TODO: 调用 array_map(arr2, size2, cube);
    // print_array("立方后", arr2, size2);

    // 测试用例 3：取负
    int arr3[] = {5, -3, 8, -1, 0};
    int size3 = 5;
    printf("\n");
    print_array("原始数组", arr3, size3);
    // TODO: 调用 array_map(arr3, size3, negate);
    // print_array("取负后", arr3, size3);

    // 测试用例 4：加倍
    int arr4[] = {10, 20, 30};
    int size4 = 3;
    printf("\n");
    print_array("原始数组", arr4, size4);
    // TODO: 调用 array_map(arr4, size4, double_value);
    // print_array("加倍后", arr4, size4);

    printf("\n========== 练习完成 ==========\n");
    return 0;
}
