#第 2 课：指针与内存管理 🔗

## 🎯 核心概念

    掌握 C 语言最强大也最危险的特性： 1. **指针 **：直接操作内存地址 2. **动态内存 **：运行时分配和释放内存 3. **内存安全 **：避免泄漏、悬空指针和缓冲区溢出

    ## 📚 指针基础

    ## #1. 指针的本质

```c int num = 42;
int *ptr = &num; // ptr 存储 num 的地址

printf("num 的值：%d\n", num);
printf("num 的地址：%p\n", &num);
printf("ptr 存储的地址：%p\n", ptr);
printf("通过 ptr 访问值：%d\n", *ptr);
```

            * *
        关键概念： * *- `&` -
    取地址操作符 - `*` - 解引用操作符 - 指针变量存储的是地址，不是值

    ## #2. 指针运算

```c int arr[] = {10, 20, 30, 40, 50};
int *p = arr;

// 指针算术
p + 1;    // 指向 arr[1]
*(p + 2); // 等价于 arr[2]
p++;      // 移动到下一个元素
```

                * *
            重要规则： * *- `ptr +
        n` 实际移动 `n * sizeof(类型)` 字节
        - 只能对数组或动态分配的内存进行指针运算

        ## #3. const 与指针

    | 声明 | 含义 | 能否修改值 | 能否改变指向 |
    | -- -- --| -- -- --| -- -- -- -- -- -| -- -- -- -- -- -- -|
    | `const int *p` | 指向常量的指针 | ❌ | ✅ |
    | `int *const p` | 常量指针 | ✅ | ❌ |
    | `const int *const p` | 指向常量的常量指针 | ❌ | ❌ |

    ## 🛠️ 动态内存管理

    ## #内存分配函数

    | 函数 | 用途 | 初始化 |
    | -- -- --| -- -- --| -- -- -- --|
    | `malloc(size)` | 分配 size 字节 | ❌ 未初始化 |
    | `calloc(n, size)` | 分配 n 个 size 字节 | ✅ 清零 |
    | `realloc(ptr, size)` | 重新调整大小 | 保留原内容 |
    | `free(ptr)` | 释放内存 | -|

    ## #正确的使用模式

```c
    // 1. 分配内存
    int *arr = (int *)malloc(10 * sizeof(int));

// 2. 检查分配是否成功
if (arr == NULL)
{
    fprintf(stderr, "内存分配失败！\n");
    return -1;
}

// 3. 使用内存
for (int i = 0; i < 10; i++)
{
    arr[i] = i * 10;
}

// 4. 释放内存
free(arr);

// 5. 置空指针（最佳实践）
arr = NULL;
```

    ## ⚠️ 常见陷阱与最佳实践

    ## #1. 内存泄漏

```c
    // ❌ 错误：忘记释放
    void bad_function()
{
    int *p = (int *)malloc(100 * sizeof(int));
    // 忘记 free(p)
} // 内存泄漏！

// ✅ 正确：确保释放
void good_function()
{
    int *p = (int *)malloc(100 * sizeof(int));
    if (p == NULL)
        return;

    // 使用内存...

    free(p);
    p = NULL;
}
```

    ## #2. 悬空指针

```c
    // ❌ 危险：使用已释放的内存
    int *p = (int *)malloc(sizeof(int));
free(p);
*p = 42; // 未定义行为！

// ✅ 安全：释放后置空
int *p = (int *)malloc(sizeof(int));
free(p);
p = NULL; // 防止误用
```

    ## #3. 重复释放

```c
        // ❌ 错误：重复 free
        free(p);
free(p); // 崩溃！

// ✅ 正确：释放后置空
free(p);
p = NULL;
if (p != NULL)
{
    free(p); // 不会执行
}
```

    ## #4. 数组越界

```c
    // ❌ 危险：越界访问
    int arr[5];
arr[10] = 100; // 未定义行为！

// ✅ 安全：边界检查
if (index >= 0 && index < 5)
{
    arr[index] = value;
}
```

    ## 🚀 高级技术

    ## #1. 智能指针（引用计数）

```c SmartPtr *sp1 = SmartPtr_create(data, size);
SmartPtr *sp2 = SmartPtr_retain(sp1); // 共享所有权

SmartPtr_release(sp1); // 引用计数 -1
SmartPtr_release(sp2); // 归零时自动释放
```

        **优势： **-自动内存管理 -
    避免内存泄漏 - 类似 C++ 的 `shared_ptr`

    ## #2. 动态数组

```c DynamicArray *arr = DynamicArray_create(10);

for (int i = 0; i < 100; i++)
{
    DynamicArray_push(arr, i); // 自动扩容
}

DynamicArray_destroy(arr);
```

    ## #3. 内存池

```c MemoryPool *pool = MemoryPool_create(64, 100);

void *obj1 = MemoryPool_alloc(pool);
void *obj2 = MemoryPool_alloc(pool);

MemoryPool_free(pool, obj1);
MemoryPool_free(pool, obj2);

MemoryPool_destroy(pool);
```

        **优势： **-减少系统调用开销 -
    提高性能 - 适合频繁分配 / 释放的场景

                              ## 💻 实践练习

                              ## #编译和运行：

```bash cd 03_pointers_memory

#编译所有程序
                              make

#运行基础演示
                                  ./
                   pointer_demo

#运行高级演示
                       ./
                   advanced_demo

#运行所有演示
                       make run

#清理
                           make clean
```

                   ## #使用 Valgrind 检测内存问题：

```bash
#安装 Valgrind（macOS）
                       brew install valgrind

#检测内存泄漏
                           valgrind-- leak -
    check = full./ pointer_demo

#检测未初始化内存
                       valgrind-- track -
            origins = yes./ pointer_demo
```

                      ## 🎯 作业挑战

                      ## #任务 1：实现字符串工具函数

                      编写以下函数（不使用标准库）：
```c char *my_strdup(const char *str);       // 复制字符串
char *my_strcat(char *dest, const char *src); // 拼接字符串
void my_strrev(char *str);                    // 反转字符串
```

            * *
        要求： * *-正确管理内存 -
    使用 Valgrind 验证无内存泄漏

    ## #任务 2：实现链表

    创建一个单向链表：
```c typedef struct Node
{
    int data;
    struct Node *next;
} Node;

Node *List_create(int data);
void List_append(Node **head, int data);
void List_print(Node *head);
void List_destroy(Node **head);
```

    ## #任务 3：二维矩阵运算

    实现动态分配的矩阵加法：
```c int **
    Matrix_create(int rows, int cols);
void Matrix_add(int **A, int **B, int **C, int rows, int cols);
void Matrix_destroy(int **matrix, int rows);
```

    ## #任务 4：内存泄漏猎手 🔍

    以下代码有多处内存问题，找出并修复：
```c void
    buggy_function()
{
    int *arr1 = malloc(10 * sizeof(int));
    int *arr2 = malloc(20 * sizeof(int));

    arr1 = arr2; // 问题 1：？

    free(arr1);
    free(arr2); // 问题 2：？

    arr1[0] = 10; // 问题 3：？
}
```

    ## 📊 性能对比

    ## #栈 vs 堆分配

    | 特性 | 栈（Stack） | 堆（Heap） |
    | -- -- --| -- -- -- -- -- --| -- -- -- -- -- --|
    | 分配速度 | 极快（移动指针） | 较慢（系统调用） |
    | 大小限制 | 小（通常几 MB） | 大（可达几 GB） |
    | 生命周期 | 自动管理 | 手动管理 |
    | 分配方式 | `int arr[10]` | `malloc()` |

    **选择建议： * *
            -小型固定大小数据 → 栈
        - 大型或动态大小数据 → 堆
        - 需要跨函数传递 → 堆

              ## 🤔 深入思考

              ## #问题 1：为什么需要手动内存管理？ *
              *提示： **对比 C、C++ 和 Java / Python 的设计哲学

              ## #问题 2：智能指针的开销是什么？ *
              *提示： **考虑引用计数的原子操作和额外内存

              ## #问题 3：内存对齐是什么？ *
              *提示： **为什么 `sizeof(struct)` 可能比字段总和大？

              ## 📖 下一课预告

                  **第 3 课：函数指针与回调机制 ** 🎯 -
        函数指针的声明和使用
        - 回调函数模式
        - 实现通用排序和查找
        - 模拟面向对象的多态

        -- -

        ## 🏆 学习成果检验

        完成本课后，你应该能够：
        - ✅ 熟练使用指针访问和操作内存
        - ✅ 正确使用 malloc / free 管理动态内存
        - ✅ 识别和避免内存泄漏、悬空指针
        - ✅ 实现基本的数据结构（链表、动态数组）
        - ✅ 使用 Valgrind 调试内存问题

                  * *
              下一步： * *完成所有练习后，准备好探索函数指针的强大功能！🚀
