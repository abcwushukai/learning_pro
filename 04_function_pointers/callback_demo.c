/*
 * callback_demo.c - 回调函数演示
 *
 * 演示回调机制在实际编程中的应用
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// ===== 1. 通用数组操作 =====
typedef void (*ElementCallback)(int element, int index, void *user_data);

void array_foreach(int *arr, int size, ElementCallback callback, void *user_data)
{
    for (int i = 0; i < size; i++)
    {
        callback(arr[i], i, user_data);
    }
}

// 回调函数示例
void print_element(int element, int index, void *user_data)
{
    printf("  [%d] = %d\n", index, element);
}

void sum_element(int element, int index, void *user_data)
{
    int *sum = (int *)user_data;
    *sum += element;
}

void count_even(int element, int index, void *user_data)
{
    if (element % 2 == 0)
    {
        int *count = (int *)user_data;
        (*count)++;
    }
}

void demo_array_callbacks()
{
    printf("\n========== 数组回调演示 ==========\n");

    int arr[] = {10, 25, 30, 15, 40, 33, 28};
    int size = 7;

    printf("\n1. 打印所有元素：\n");
    array_foreach(arr, size, print_element, NULL);

    printf("\n2. 计算总和：\n");
    int sum = 0;
    array_foreach(arr, size, sum_element, &sum);
    printf("  总和 = %d\n", sum);

    printf("\n3. 统计偶数数量：\n");
    int count = 0;
    array_foreach(arr, size, count_even, &count);
    printf("  偶数数量 = %d\n", count);
}

// ===== 2. 过滤器回调 =====
typedef bool (*FilterCallback)(int element);

int *array_filter(int *arr, int size, FilterCallback filter, int *out_size)
{
    // 第一次遍历：计算结果数量
    int count = 0;
    for (int i = 0; i < size; i++)
    {
        if (filter(arr[i]))
        {
            count++;
        }
    }

    // 分配结果数组
    int *result = (int *)malloc(count * sizeof(int));
    if (result == NULL)
    {
        *out_size = 0;
        return NULL;
    }

    // 第二次遍历：填充结果
    int idx = 0;
    for (int i = 0; i < size; i++)
    {
        if (filter(arr[i]))
        {
            result[idx++] = arr[i];
        }
    }

    *out_size = count;
    return result;
}

// 过滤器函数
bool is_even(int n)
{
    return n % 2 == 0;
}

bool is_positive(int n)
{
    return n > 0;
}

bool is_greater_than_10(int n)
{
    return n > 10;
}

void demo_filter()
{
    printf("\n========== 过滤器回调演示 ==========\n");

    int arr[] = {-5, 10, 25, -3, 30, 15, 40, -8, 33, 28};
    int size = 10;

    printf("原始数组: ");
    for (int i = 0; i < size; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // 过滤偶数
    int even_size;
    int *even_arr = array_filter(arr, size, is_even, &even_size);
    printf("\n偶数: ");
    for (int i = 0; i < even_size; i++)
    {
        printf("%d ", even_arr[i]);
    }
    printf("\n");
    free(even_arr);

    // 过滤正数
    int pos_size;
    int *pos_arr = array_filter(arr, size, is_positive, &pos_size);
    printf("正数: ");
    for (int i = 0; i < pos_size; i++)
    {
        printf("%d ", pos_arr[i]);
    }
    printf("\n");
    free(pos_arr);

    // 过滤大于10的数
    int gt10_size;
    int *gt10_arr = array_filter(arr, size, is_greater_than_10, &gt10_size);
    printf("大于10: ");
    for (int i = 0; i < gt10_size; i++)
    {
        printf("%d ", gt10_arr[i]);
    }
    printf("\n");
    free(gt10_arr);
}

// ===== 3. Map 映射回调 =====
typedef int (*MapCallback)(int element);

void array_map(int *arr, int size, MapCallback mapper)
{
    for (int i = 0; i < size; i++)
    {
        arr[i] = mapper(arr[i]);
    }
}

int square(int n)
{
    return n * n;
}

int double_value(int n)
{
    return n * 2;
}

int increment(int n)
{
    return n + 1;
}

void demo_map()
{
    printf("\n========== Map 映射回调演示 ==========\n");

    int arr1[] = {1, 2, 3, 4, 5};
    int arr2[] = {1, 2, 3, 4, 5};
    int arr3[] = {1, 2, 3, 4, 5};
    int size = 5;

    printf("原始数组: ");
    for (int i = 0; i < size; i++)
    {
        printf("%d ", arr1[i]);
    }
    printf("\n");

    array_map(arr1, size, square);
    printf("平方: ");
    for (int i = 0; i < size; i++)
    {
        printf("%d ", arr1[i]);
    }
    printf("\n");

    array_map(arr2, size, double_value);
    printf("加倍: ");
    for (int i = 0; i < size; i++)
    {
        printf("%d ", arr2[i]);
    }
    printf("\n");

    array_map(arr3, size, increment);
    printf("递增: ");
    for (int i = 0; i < size; i++)
    {
        printf("%d ", arr3[i]);
    }
    printf("\n");
}

// ===== 4. 事件处理系统 =====
#define MAX_HANDLERS 10

typedef enum
{
    EVENT_BUTTON_CLICK,
    EVENT_KEY_PRESS,
    EVENT_MOUSE_MOVE,
    EVENT_TIMER
} EventType;

typedef void (*EventHandler)(EventType event, void *data);

typedef struct
{
    EventHandler handlers[MAX_HANDLERS];
    int handler_count;
} EventSystem;

EventSystem event_system = {.handler_count = 0};

void register_event_handler(EventHandler handler)
{
    if (event_system.handler_count < MAX_HANDLERS)
    {
        event_system.handlers[event_system.handler_count++] = handler;
    }
}

void trigger_event(EventType event, void *data)
{
    for (int i = 0; i < event_system.handler_count; i++)
    {
        event_system.handlers[i](event, data);
    }
}

// 事件处理器实现
void logger_handler(EventType event, void *data)
{
    const char *event_names[] = {
        "BUTTON_CLICK",
        "KEY_PRESS",
        "MOUSE_MOVE",
        "TIMER"};
    printf("  [日志] 事件: %s\n", event_names[event]);
}

void analytics_handler(EventType event, void *data)
{
    static int event_count = 0;
    event_count++;
    printf("  [分析] 总事件数: %d\n", event_count);
}

void ui_handler(EventType event, void *data)
{
    switch (event)
    {
    case EVENT_BUTTON_CLICK:
        printf("  [UI] 按钮被点击！\n");
        break;
    case EVENT_KEY_PRESS:
        printf("  [UI] 键盘按下: %c\n", *(char *)data);
        break;
    case EVENT_MOUSE_MOVE:
        printf("  [UI] 鼠标移动\n");
        break;
    case EVENT_TIMER:
        printf("  [UI] 定时器触发\n");
        break;
    }
}

void demo_event_system()
{
    printf("\n========== 事件处理系统演示 ==========\n");

    // 注册事件处理器
    register_event_handler(logger_handler);
    register_event_handler(analytics_handler);
    register_event_handler(ui_handler);

    // 触发各种事件
    printf("\n触发按钮点击事件：\n");
    trigger_event(EVENT_BUTTON_CLICK, NULL);

    printf("\n触发键盘按下事件：\n");
    char key = 'A';
    trigger_event(EVENT_KEY_PRESS, &key);

    printf("\n触发鼠标移动事件：\n");
    trigger_event(EVENT_MOUSE_MOVE, NULL);

    printf("\n触发定时器事件：\n");
    trigger_event(EVENT_TIMER, NULL);
}

// ===== 5. 排序回调 =====
typedef struct
{
    char name[50];
    int age;
    float salary;
} Employee;

int compare_by_name(const void *a, const void *b)
{
    return strcmp(((Employee *)a)->name, ((Employee *)b)->name);
}

int compare_by_age(const void *a, const void *b)
{
    return ((Employee *)a)->age - ((Employee *)b)->age;
}

int compare_by_salary(const void *a, const void *b)
{
    float diff = ((Employee *)a)->salary - ((Employee *)b)->salary;
    return (diff > 0) ? 1 : (diff < 0) ? -1
                                        : 0;
}

void print_employees(Employee *employees, int count)
{
    printf("\n%-15s %-5s %-10s\n", "姓名", "年龄", "薪资");
    printf("-------------------------------------\n");
    for (int i = 0; i < count; i++)
    {
        printf("%-15s %-5d $%.2f\n",
               employees[i].name,
               employees[i].age,
               employees[i].salary);
    }
}

void demo_custom_sort()
{
    printf("\n========== 自定义排序回调演示 ==========\n");

    Employee employees[] = {
        {"张三", 28, 5500.0},
        {"李四", 35, 7200.0},
        {"王五", 22, 4800.0},
        {"赵六", 31, 6300.0},
        {"钱七", 26, 5200.0}};

    int count = 5;

    printf("原始数据：");
    print_employees(employees, count);

    // 按姓名排序
    Employee emp_copy1[5];
    memcpy(emp_copy1, employees, sizeof(employees));
    qsort(emp_copy1, count, sizeof(Employee), compare_by_name);
    printf("\n按姓名排序：");
    print_employees(emp_copy1, count);

    // 按年龄排序
    Employee emp_copy2[5];
    memcpy(emp_copy2, employees, sizeof(employees));
    qsort(emp_copy2, count, sizeof(Employee), compare_by_age);
    printf("\n按年龄排序：");
    print_employees(emp_copy2, count);

    // 按薪资排序
    Employee emp_copy3[5];
    memcpy(emp_copy3, employees, sizeof(employees));
    qsort(emp_copy3, count, sizeof(Employee), compare_by_salary);
    printf("\n按薪资排序：");
    print_employees(emp_copy3, count);
}

// ===== 主函数 =====
int main()
{
    printf("========== 回调函数完全指南 ==========\n");

    // 1. 数组回调
    demo_array_callbacks();

    // 2. 过滤器
    demo_filter();

    // 3. Map 映射
    demo_map();

    // 4. 事件系统
    demo_event_system();

    // 5. 自定义排序
    demo_custom_sort();

    printf("\n========== 程序结束 ==========\n");
    return 0;
}
