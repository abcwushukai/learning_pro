# 函数指针练习题

## 练习 1：通用 Map 函数

实现一个通用的 `map` 函数，将一个函数应用到数组的每个元素上。

**文件：** `exercise1_map.c`

**要求：**
```c
typedef int (*MapFunction)(int);

void array_map(int* arr, int size, MapFunction mapper);

// 测试函数
int square(int x) { return x * x; }
int cube(int x) { return x * x * x; }
int negate(int x) { return -x; }
```

**测试用例：**
- 输入: [1, 2, 3, 4, 5], mapper=square → 输出: [1, 4, 9, 16, 25]
- 输入: [1, 2, 3], mapper=cube → 输出: [1, 8, 27]

---

## 练习 2：命令模式

实现一个简单的命令系统，支持命令执行和撤销。

**文件：** `exercise2_command.c`

**要求：**
```c
typedef struct {
    void (*execute)(void* data);
    void (*undo)(void* data);
    void* data;
    char description[50];
} Command;

void execute_command(Command* cmd);
void undo_last_command();
```

**示例命令：**
- 添加数字命令
- 删除数字命令
- 修改数字命令

---

## 练习 3：观察者模式

实现一个简单的观察者模式（发布-订阅系统）。

**文件：** `exercise3_observer.c`

**要求：**
```c
typedef void (*Observer)(void* data);

void subject_attach(Observer observer);
void subject_detach(Observer observer);
void subject_notify(void* data);
```

**测试场景：**
- 温度传感器通知多个观察者
- 支持动态注册和注销观察者

---

## 练习 4：通用排序

扩展标准库的 `qsort`，支持对任意结构体排序。

**文件：** `exercise4_generic_sort.c`

**要求：**
```c
typedef struct {
    char name[50];
    int age;
    float salary;
} Employee;

int compare_by_age(const void* a, const void* b);
int compare_by_name(const void* a, const void* b);
int compare_by_salary(const void* a, const void* b);
```

**测试用例：**
- 创建至少 5 个员工记录
- 分别按姓名、年龄、薪资排序并输出

---

## 练习 5：简单虚拟机

创建一个基于函数指针的指令执行器（栈式虚拟机）。

**文件：** `exercise5_vm.c`

**要求：**
```c
typedef enum {
    OP_PUSH,    // 压栈
    OP_POP,     // 出栈
    OP_ADD,     // 加法
    OP_SUB,     // 减法
    OP_MUL,     // 乘法
    OP_DIV,     // 除法
    OP_PRINT    // 打印栈顶
} OpCode;

typedef void (*Instruction)(int* stack, int* sp);

void vm_execute(OpCode* program, int size);
```

**测试程序：**
```
PUSH 10
PUSH 20
ADD      // 结果: 30
PRINT
PUSH 5
MUL      // 结果: 150
PRINT
```

---

## 练习 6：函数指针表（高级）

实现一个简单的计算器，使用函数指针表处理不同的运算符。

**文件：** `exercise6_calculator.c`

**要求：**
- 支持 +、-、*、/、%、^ (幂运算)
- 使用函数指针数组索引操作
- 处理除零错误

---

## 练习 7：插件系统（高级）

实现一个简单的插件加载系统。

**文件：** `exercise7_plugin.c`

**要求：**
```c
typedef struct {
    const char* name;
    const char* version;
    int (*init)(void);
    void (*cleanup)(void);
    void (*execute)(void* args);
} Plugin;

void register_plugin(Plugin* plugin);
void load_all_plugins();
void execute_plugins(void* args);
void cleanup_plugins();
```

**测试插件：**
- Logger 插件
- Analytics 插件
- Validator 插件

---

## 编译和运行

```bash
# 编译单个练习
gcc -Wall -Wextra -std=c11 -o exercise1 exercise1_map.c

# 编译所有练习
make exercises

# 运行特定练习
./exercise1
```

---

## 评分标准

- **基础分 (60%)**: 功能实现正确
- **代码质量 (20%)**: 代码清晰、注释完整
- **错误处理 (10%)**: 正确处理边界情况和错误
- **效率 (10%)**: 合理的时间和空间复杂度

---

## 提示

1. 函数指针类型声明可以用 `typedef` 简化
2. 注意函数指针可能为 `NULL` 的情况
3. 回调函数通常需要 `void*` 作为用户数据参数
4. 使用虚函数表时，确保正确初始化所有函数指针
5. 多态调用时，总是通过基类指针/接口调用

---

## 额外挑战

1. 实现一个完整的事件系统（支持事件优先级）
2. 创建一个基于函数指针的状态机框架
3. 实现一个简单的表达式求值器（使用递归下降解析）
4. 设计一个游戏实体组件系统（ECS）的简化版本

祝你学习愉快！🚀
