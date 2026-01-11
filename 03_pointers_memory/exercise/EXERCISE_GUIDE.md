# 详细练习指导 📚

## 练习 1：字符串工具函数

### 目标
理解字符串与指针的关系，掌握动态内存分配。

### 实现提示

#### `my_strdup` - 字符串复制
```c
char* my_strdup(const char* str)
{
    // 1. 检查输入
    if (str == NULL) {
        return NULL;
    }

    // 2. 计算长度（包括 \0）
    size_t len = strlen(str) + 1;

    // 3. 分配内存
    char* new_str = (char*)malloc(len);
    if (new_str == NULL) {
        return NULL;
    }

    // 4. 复制内容
    for (size_t i = 0; i < len; i++) {
        new_str[i] = str[i];
    }

    return new_str;
}
```

**关键点：**
- 别忘了 `\0` 结束符
- 检查 `malloc` 返回值
- 调用者负责 `free`

---

#### `my_strcat` - 字符串拼接
```c
char* my_strcat(const char* str1, const char* str2)
{
    if (str1 == NULL || str2 == NULL) {
        return NULL;
    }

    size_t len1 = strlen(str1);
    size_t len2 = strlen(str2);

    // 分配足够的空间
    char* result = (char*)malloc(len1 + len2 + 1);
    if (result == NULL) {
        return NULL;
    }

    // 复制第一个字符串
    // 复制第二个字符串
    // 添加 \0

    return result;
}
```

**思考：**
- 为什么返回新字符串而不是修改原字符串？
- 如果需要拼接多个字符串，如何优化？

---

#### `my_strrev` - 字符串反转
```c
void my_strrev(char* str)
{
    if (str == NULL) {
        return;
    }

    size_t len = strlen(str);
    // 双指针法：头尾交换
    for (size_t i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = temp;
    }
}
```

---

## 练习 2：链表数据结构

### 目标
理解指针的指针、动态数据结构。

### 关键概念

#### 为什么需要 `Node**`？
```c
// ❌ 错误：无法修改 head 指针
void List_prepend_wrong(Node* head, int data)
{
    Node* new_node = Node_create(data);
    new_node->next = head;
    head = new_node;  // 只修改了局部变量！
}

// ✅ 正确：使用指针的指针
void List_prepend(Node** head, int data)
{
    Node* new_node = Node_create(data);
    new_node->next = *head;
    *head = new_node;  // 修改了外部的 head
}
```

### 实现提示

#### 链表反转
```c
void List_reverse(Node** head)
{
    if (head == NULL || *head == NULL) {
        return;
    }

    Node* prev = NULL;
    Node* curr = *head;
    Node* next = NULL;

    while (curr != NULL) {
        next = curr->next;  // 保存下一个节点
        curr->next = prev;  // 反转指针
        prev = curr;        // 前进
        curr = next;
    }

    *head = prev;
}
```

**绘制图示理解：**
```
原链表：  1 -> 2 -> 3 -> NULL
反转后：  3 -> 2 -> 1 -> NULL
```

---

## 练习 3：动态矩阵运算

### 目标
掌握多级指针、二维数组的内存布局。

### 两种分配方式

#### 方式 1：指针数组（不连续）
```c
int** Matrix_create(int rows, int cols)
{
    int** matrix = (int**)malloc(rows * sizeof(int*));
    if (matrix == NULL) {
        return NULL;
    }

    for (int i = 0; i < rows; i++) {
        matrix[i] = (int*)malloc(cols * sizeof(int));
        if (matrix[i] == NULL) {
            // 回滚已分配的内存
            for (int j = 0; j < i; j++) {
                free(matrix[j]);
            }
            free(matrix);
            return NULL;
        }
    }

    return matrix;
}
```

**内存布局：**
```
matrix ──┐
         │
         ├──> [ ptr ]  ──> [1][2][3]
         ├──> [ ptr ]  ──> [4][5][6]
         └──> [ ptr ]  ──> [7][8][9]
```

#### 方式 2：连续内存（推荐）
```c
int** Matrix_create_contiguous(int rows, int cols)
{
    // 分配指针数组
    int** matrix = (int**)malloc(rows * sizeof(int*));
    if (matrix == NULL) return NULL;

    // 分配连续的数据块
    int* data = (int*)malloc(rows * cols * sizeof(int));
    if (data == NULL) {
        free(matrix);
        return NULL;
    }

    // 设置每行的指针
    for (int i = 0; i < rows; i++) {
        matrix[i] = data + i * cols;
    }

    return matrix;
}
```

**优势：**
- 更好的缓存局部性
- 更少的内存碎片
- 更快的访问速度

---

## 练习 4：内存泄漏修复

### 问题分析

#### Bug 1：忘记释放
```c
void buggy_function1() {
    int* arr = malloc(10 * sizeof(int));
    // ❌ 忘记 free(arr)
}
```

**修复：**
```c
void fixed_function1() {
    int* arr = malloc(10 * sizeof(int));
    if (arr == NULL) return;

    // 使用 arr...

    free(arr);
}
```

#### Bug 2：丢失指针 + 重复释放
```c
void buggy_function2() {
    char* str1 = malloc(20);
    char* str2 = malloc(30);
    str1 = str2;  // ❌ 丢失了原 str1 的地址
    free(str1);
    free(str2);   // ❌ 重复释放同一内存
}
```

**修复：**
```c
void fixed_function2() {
    char* str1 = malloc(20);
    char* str2 = malloc(30);

    // 使用 str1 和 str2...

    free(str1);
    free(str2);
}
```

---

## 练习 5：内存分配器

### 目标
深入理解内存管理机制。

### 设计思路

#### 数据结构
```c
typedef struct MemoryBlock {
    size_t size;            // 块大小
    int is_free;            // 是否空闲
    struct MemoryBlock* next;  // 下一个块
} MemoryBlock;

static MemoryBlock* head = NULL;
static void* memory_pool = NULL;
```

#### 首次适应算法
```c
void* Allocator_malloc(size_t size)
{
    MemoryBlock* current = head;

    // 查找第一个足够大的空闲块
    while (current != NULL) {
        if (current->is_free && current->size >= size) {
            current->is_free = 0;
            return (void*)(current + 1);  // 返回数据区
        }
        current = current->next;
    }

    return NULL;  // 没有足够的空闲块
}
```

### 测试用例
```c
int main()
{
    Allocator_init(1024);  // 1KB 内存池

    int* arr1 = Allocator_malloc(10 * sizeof(int));
    int* arr2 = Allocator_malloc(20 * sizeof(int));

    Allocator_print_status();  // 查看内存布局

    Allocator_free(arr1);
    Allocator_free(arr2);

    Allocator_destroy();
    return 0;
}
```

---

## 📊 测试清单

### 内存安全检查
```bash
# 编译时开启警告
gcc -Wall -Wextra -fsanitize=address -g exercise1.c -o exercise1

# 运行 Valgrind
valgrind --leak-check=full \
         --show-leak-kinds=all \
         --track-origins=yes \
         ./exercise1

# 使用 AddressSanitizer
./exercise1
```

### 预期输出（Valgrind）
```
HEAP SUMMARY:
    in use at exit: 0 bytes in 0 blocks
  total heap usage: X allocs, X frees, Y bytes allocated

All heap blocks were freed -- no leaks are possible
```

---

## 💡 调试技巧

### 1. 打印指针信息
```c
printf("指针地址：%p\n", (void*)ptr);
printf("指针指向的值：%d\n", *ptr);
printf("指针大小：%zu\n", sizeof(ptr));
```

### 2. 使用 GDB
```bash
gdb ./program
(gdb) break main
(gdb) run
(gdb) print *ptr
(gdb) print ptr
(gdb) x/10wx ptr  # 查看内存
```

### 3. 条件编译调试宏
```c
#ifdef DEBUG
    #define DEBUG_PRINT(fmt, ...) \
        printf("[DEBUG] %s:%d: " fmt, __FILE__, __LINE__, ##__VA_ARGS__)
#else
    #define DEBUG_PRINT(fmt, ...)
#endif

// 使用
DEBUG_PRINT("ptr = %p\n", ptr);
```

---

## 🎯 学习成果

完成所有练习后，你应该能够：
- ✅ 熟练使用指针操作内存
- ✅ 正确管理动态内存（无泄漏）
- ✅ 实现常见数据结构
- ✅ 使用工具调试内存问题
- ✅ 理解内存分配的底层机制

**下一步：** 探索函数指针和回调机制！🚀
