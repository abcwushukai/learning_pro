# 练习指南 📝

## 🎯 练习目标

通过实践巩固指针和内存管理的核心概念。

## 📋 练习列表

### 练习 1：字符串工具函数 ⭐⭐
**文件：** `exercise1_string_utils.c`

实现以下函数：
```c
// 复制字符串（类似 strdup）
char* my_strdup(const char* str);

// 拼接字符串（类似 strcat，但返回新字符串）
char* my_strcat(const char* str1, const char* str2);

// 反转字符串（原地修改）
void my_strrev(char* str);

// 字符串分割（类似 strtok，但不修改原字符串）
char** my_strsplit(const char* str, char delim, int* count);
```

**要求：**
1. 正确处理空指针
2. 使用 `malloc` 分配内存
3. 不使用标准库字符串函数（除了 `strlen`）
4. 使用 Valgrind 验证无内存泄漏

---

### 练习 2：链表数据结构 ⭐⭐⭐
**文件：** `exercise2_linked_list.c`

实现单向链表的完整操作：
```c
typedef struct Node {
    int data;
    struct Node* next;
} Node;

// 创建节点
Node* Node_create(int data);

// 在头部插入
void List_prepend(Node** head, int data);

// 在尾部插入
void List_append(Node** head, int data);

// 删除节点（按值）
void List_remove(Node** head, int data);

// 查找节点
Node* List_find(Node* head, int data);

// 反转链表
void List_reverse(Node** head);

// 打印链表
void List_print(Node* head);

// 销毁链表
void List_destroy(Node** head);
```

**挑战：**
- 实现双向链表
- 实现链表排序（归并排序）

---

### 练习 3：动态矩阵运算 ⭐⭐⭐
**文件：** `exercise3_matrix.c`

实现动态分配的矩阵操作：
```c
// 创建 m x n 矩阵
int** Matrix_create(int rows, int cols);

// 填充矩阵
void Matrix_fill(int** matrix, int rows, int cols, int value);

// 矩阵加法
int** Matrix_add(int** A, int** B, int rows, int cols);

// 矩阵乘法
int** Matrix_multiply(int** A, int** B, int m, int n, int p);

// 转置矩阵
int** Matrix_transpose(int** matrix, int rows, int cols);

// 打印矩阵
void Matrix_print(int** matrix, int rows, int cols);

// 销毁矩阵
void Matrix_destroy(int** matrix, int rows);
```

**注意：**
- 正确处理内存分配失败
- 考虑使用连续内存分配提高性能

---

### 练习 4：内存泄漏猎手 🔍 ⭐⭐
**文件：** `exercise4_fix_bugs.c`

修复以下代码中的所有内存问题：

```c
void buggy_function1() {
    int* arr = malloc(10 * sizeof(int));
    // 忘记 free
}

void buggy_function2() {
    char* str1 = malloc(20);
    char* str2 = malloc(30);
    str1 = str2;  // 内存泄漏
    free(str1);
    free(str2);   // 重复释放
}

void buggy_function3() {
    int* p = malloc(sizeof(int));
    free(p);
    *p = 42;      // 悬空指针
}

void buggy_function4() {
    int arr[5];
    int* p = arr;
    p += 10;
    *p = 100;     // 越界访问
}
```

---

### 练习 5：实现简单的内存分配器 ⭐⭐⭐⭐
**文件：** `exercise5_allocator.c`

实现一个简单的内存分配器（首次适应算法）：

```c
typedef struct MemoryBlock {
    size_t size;
    int is_free;
    struct MemoryBlock* next;
} MemoryBlock;

// 初始化内存池
void Allocator_init(size_t total_size);

// 分配内存
void* Allocator_malloc(size_t size);

// 释放内存
void Allocator_free(void* ptr);

// 打印内存使用情况
void Allocator_print_status();

// 销毁分配器
void Allocator_destroy();
```

**挑战：**
- 实现内存碎片整理
- 实现最佳适应算法
- 添加调试模式（追踪所有分配）

---

## 🛠️ 编译和测试

```bash
# 编译单个练习
gcc -Wall -g exercise1_string_utils.c -o exercise1

# 使用 Valgrind 检测内存问题
valgrind --leak-check=full --show-leak-kinds=all ./exercise1

# 使用提供的测试套件
make test
```

## ✅ 验收标准

每个练习都必须满足：
1. ✅ 功能正确（通过所有测试用例）
2. ✅ 无内存泄漏（Valgrind 报告 0 leaks）
3. ✅ 无未定义行为（Valgrind 无错误）
4. ✅ 代码规范（注释清晰、命名合理）

## 📚 参考答案

完成练习后，可以参考 `answer/` 目录中的参考实现。

**建议：** 先独立完成，再对比参考答案。

## 💡 提示

### 调试技巧：
1. 使用 `printf` 打印指针地址和值
2. 使用 GDB 单步调试：`gdb ./program`
3. 在每次 `free` 后立即置空指针
4. 绘制内存布局图理解指针关系

### 常见错误：
- 忘记检查 `malloc` 返回值
- 忘记 `free` 分配的内存
- 使用已释放的指针
- 数组下标越界
- 字符串忘记预留 `\0` 的空间

## 🏆 进阶挑战

完成基础练习后，尝试：
1. 实现一个通用的动态数组（类似 C++ 的 `vector`）
2. 实现一个哈希表
3. 使用函数指针实现通用排序
4. 实现垃圾回收器（标记-清除算法）

---

**祝你好运！记住：调试内存问题需要耐心和细心。🚀**
