#第 4 课：函数指针与回调机制 🎯

## 🎯 核心概念

        掌握 C 语言最灵活的特性之一： 1. *
    *函数指针 **：将函数作为数据传递 2. * *回调机制 **：实现事件驱动编程 3. * *多态模拟 **：在 C 中实现面向对象的多态性 4. * *策略模式 **：动态选择算法

                                                                                                                             ## 📚 函数指针基础

                                                                                                                             ## #1. 函数指针的声明

```c
                                                                                                                             // 普通函数
                                                                                                                             int add(int a, int b)
{
    return a + b;
}

// 函数指针声明
int (*func_ptr)(int, int);

// 赋值
func_ptr = add;

// 调用
int result = func_ptr(3, 5); // 等价于 add(3, 5)
```

        * *
    关键语法： * *
```c 返回类型 (*指针名)(参数类型列表);
```

    ## #2. 函数指针的不同写法

```c
        // 三种调用方式（完全等价）
        result = func_ptr(3, 5); // 推荐写法
result = (*func_ptr)(3, 5);      // 显式解引用
result = (**func_ptr)(3, 5);     // 多重解引用也可以！
```

    ## #3. typedef 简化声明

```c
    // 不使用 typedef
    int (*operation)(int, int);

// 使用 typedef
typedef int (*Operation)(int, int);

// 使用
Operation op1 = add;
Operation op2 = subtract;
```

    ## 🔄 回调函数

    ## #什么是回调？

        * *
    回调函数： * *作为参数传递给另一个函数，在某个事件发生时被调用。

                 ## #实际应用场景

                 ####1. 通用数组遍历

```c
                 // 回调函数类型
                 typedef void (*ElementCallback)(int element, int index);

// 通用遍历函数
void array_foreach(int *arr, int size, ElementCallback callback)
{
    for (int i = 0; i < size; i++)
    {
        callback(arr[i], i); // 调用回调
    }
}

// 使用
void print_element(int element, int index)
{
    printf("[%d] = %d\n", index, element);
}

int arr[] = {10, 20, 30, 40, 50};
array_foreach(arr, 5, print_element);
```

    ####2. 通用排序（qsort）

```c
#include <stdlib.h>

    // 比较函数类型
    int compare_int_asc(const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}

int compare_int_desc(const void *a, const void *b)
{
    return (*(int *)b - *(int *)a);
}

// 使用标准库 qsort
int arr[] = {5, 2, 9, 1, 7};
qsort(arr, 5, sizeof(int), compare_int_asc);  // 升序
qsort(arr, 5, sizeof(int), compare_int_desc); // 降序
```

    ####3. 事件处理系统

```c
    // 事件类型
    typedef enum {
        EVENT_CLICK,
        EVENT_KEYPRESS,
        EVENT_MOUSE_MOVE
    } EventType;

// 事件处理器
typedef void (*EventHandler)(EventType event, void *data);

// 注册事件
void register_event(EventType event, EventHandler handler);

// 触发事件
void trigger_event(EventType event, void *data)
{
    // 调用所有注册的处理器
    for (int i = 0; i < handler_count; i++)
    {
        handlers[i](event, data);
    }
}
```

    ## 🎭 多态模拟

    ## #使用函数指针表实现多态

    ####1. 虚函数表（VTable）

```c
    // "基类"
    typedef struct
{
    void (*draw)(void *self);
    void (*move)(void *self, int x, int y);
    const char *(*get_name)(void *self);
} ShapeVTable;

// Shape "基类"
typedef struct
{
    ShapeVTable *vtable; // 虚函数表
    int x, y;
} Shape;

// Circle "派生类"
typedef struct
{
    Shape base; // 继承
    int radius;
} Circle;

// Circle 的虚函数实现
void Circle_draw(void *self)
{
    Circle *c = (Circle *)self;
    printf("Drawing Circle at (%d, %d) with radius %d\n",
           c->base.x, c->base.y, c->radius);
}

const char *Circle_get_name(void *self)
{
    return "Circle";
}

// VTable 初始化
ShapeVTable CircleVTable = {
    .draw = Circle_draw,
    .move = Shape_move, // 使用基类实现
    .get_name = Circle_get_name};

// 构造函数
Circle *Circle_create(int x, int y, int radius)
{
    Circle *c = malloc(sizeof(Circle));
    c->base.vtable = &CircleVTable;
    c->base.x = x;
    c->base.y = y;
    c->radius = radius;
    return c;
}

// 多态调用
void draw_shape(Shape *shape)
{
    shape->vtable->draw(shape); // 动态分发
}
```

    ####2. 策略模式

```c
    // 策略接口
    typedef struct
{
    void (*execute)(void *context);
    const char *name;
} Strategy;

// 策略上下文
typedef struct
{
    Strategy *strategy;
    void *data;
} Context;

// 具体策略1
void aggressive_strategy(void *context)
{
    printf("执行激进策略\n");
}

// 具体策略2
void conservative_strategy(void *context)
{
    printf("执行保守策略\n");
}

Strategy aggressive = {
    .execute = aggressive_strategy,
    .name = "Aggressive"};

Strategy conservative = {
    .execute = conservative_strategy,
    .name = "Conservative"};

// 使用
Context ctx = {.strategy = &aggressive};
ctx.strategy->execute(&ctx); // 执行激进策略

ctx.strategy = &conservative;
ctx.strategy->execute(&ctx); // 切换到保守策略
```

    ## 🛠️ 高级应用

    ## #1. 函数指针数组

```c
    // 计算器示例
    typedef int (*BinaryOp)(int, int);

int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }
int mul(int a, int b) { return a * b; }
int div_op(int a, int b) { return b != 0 ? a / b : 0; }

// 函数指针数组
BinaryOp operations[] = {add, sub, mul, div_op};
const char *op_symbols[] = {"+", "-", "*", "/"};

// 使用
for (int i = 0; i < 4; i++)
{
    printf("10 %s 5 = %d\n", op_symbols[i], operations[i](10, 5));
}
```

    ## #2. 状态机

```c
    // 状态类型
    typedef enum {
        STATE_IDLE,
        STATE_RUNNING,
        STATE_PAUSED,
        STATE_STOPPED
    } State;

// 状态处理函数
typedef State (*StateHandler)(void *context);

// 状态机
typedef struct
{
    State current_state;
    StateHandler handlers[4];
} StateMachine;

// 状态处理函数
State handle_idle(void *context)
{
    printf("Idle state\n");
    return STATE_RUNNING;
}

State handle_running(void *context)
{
    printf("Running state\n");
    return STATE_PAUSED;
}

// 初始化状态机
StateMachine sm = {
    .current_state = STATE_IDLE,
    .handlers = {handle_idle,
                 handle_running,
                 /* ... */}};

// 状态转换
void transition(StateMachine *sm)
{
    sm->current_state = sm->handlers[sm->current_state](NULL);
}
```

    ## #3. 插件系统

```c
    // 插件接口
    typedef struct
{
    const char *name;
    const char *version;
    int (*init)(void);
    void (*cleanup)(void);
    void (*execute)(void *args);
} Plugin;

// 插件注册表
Plugin *plugins[MAX_PLUGINS];
int plugin_count = 0;

// 注册插件
void register_plugin(Plugin *plugin)
{
    if (plugin_count < MAX_PLUGINS)
    {
        plugins[plugin_count++] = plugin;
        plugin->init();
    }
}

// 执行所有插件
void execute_plugins(void *args)
{
    for (int i = 0; i < plugin_count; i++)
    {
        plugins[i]->execute(args);
    }
}
```

    ## ⚠️ 常见陷阱

    ## #1. 函数指针未初始化

```c
    // ❌ 危险：未初始化的函数指针
    void (*func_ptr)(void);
func_ptr(); // 崩溃！

// ✅ 安全：检查后调用
if (func_ptr != NULL)
{
    func_ptr();
}
```

    ## #2. 类型不匹配

```c
    // ❌ 错误：参数类型不匹配
    int add(int a, int b)
{
    return a + b;
}
double (*func_ptr)(double, double) = add; // 编译警告

// ✅ 正确：类型必须完全匹配
int (*func_ptr)(int, int) = add;
```

    ## #3. 返回局部函数指针

```c
    // ❌ 危险：返回局部函数
    typedef void (*Handler)(void);

Handler get_handler()
{
    void local_func()
    { // GCC 扩展，非标准
        printf("Local\n");
    }
    return local_func; // 危险！
}

// ✅ 安全：返回全局或静态函数
void global_func()
{
    printf("Global\n");
}

Handler get_handler()
{
    return global_func;
}
```

    ## 💻 实践练习

    ## #编译和运行：

```bash
        cd 04_function_pointers

#编译所有程序
    make

#运行基础演示
        ./
    func_ptr_demo

#运行回调演示
        ./
    callback_demo

#运行多态演示
        ./
    polymorphism_demo

#运行所有演示
        make run

#清理
            make clean
```

    ## 🎯 作业挑战

    ## #任务 1：实现通用映射函数

    编写一个通用的 `map` 函数（类似函数式编程）：
```c typedef int (*MapFunction)(int);

void array_map(int *arr, int size, MapFunction mapper)
{
    // 实现：将 mapper 应用到每个元素
}

// 示例：
int square(int x) { return x * x; }
int arr[] = {1, 2, 3, 4, 5};
array_map(arr, 5, square); // arr 变为 {1, 4, 9, 16, 25}
```

    ## #任务 2：实现命令模式

    创建一个简单的命令系统：
```c typedef struct
{
    void (*execute)(void *data);
    void (*undo)(void *data);
    void *data;
} Command;

// 实现命令队列
void execute_command(Command *cmd);
void undo_last_command();
```

    ## #任务 3：实现观察者模式

```c typedef void (*Observer)(void *data);

void subject_attach(Observer observer);
void subject_detach(Observer observer);
void subject_notify(void *data);
```

    ## #任务 4：通用数据结构排序

    扩展标准库的 `qsort`，实现：
```c void
    generic_sort(void *base, size_t nmemb, size_t size,
                 int (*compare)(const void *, const void *));

// 支持对任意结构体排序
typedef struct
{
    char name[50];
    int age;
} Person;

int compare_by_age(const void *a, const void *b);
int compare_by_name(const void *a, const void *b);
```

    ## #任务 5：实现简单的虚拟机

    创建一个基于函数指针的指令执行器：
```c typedef enum {
        OP_ADD,
        OP_SUB,
        OP_MUL,
        OP_DIV,
        OP_PRINT
    } OpCode;

typedef void (*Instruction)(int *stack, int *sp);

// 实现虚拟机
void vm_execute(OpCode *program, int size);
```

    ## 📊 性能考虑

    ## #函数指针 vs 直接调用

    | 特性 | 直接调用 | 函数指针调用 |
    | -- -- --| -- -- -- -- -| -- -- -- -- -- -- -|
    | 性能 | 最快（可内联） | 稍慢（无法内联） |
    | 灵活性 | 低 | 高 |
    | 代码大小 | 可能更大 | 更小 |
    | 适用场景 | 性能关键路径 | 需要动态分发 |

    **优化建议： * *
            -热点路径避免使用函数指针 -
        考虑使用内联函数 + 条件判断 - 现代编译器可能优化间接调用

                                          ## 🤔 深入思考

                                          ## #问题 1：为什么 C++ 不需要显式使用函数指针实现多态？ * *
                                          提示： * *了解虚函数表的编译器实现

                                                   ## #问题 2：函数指针和函数闭包的区别？ *
                                          *提示： **C 没有真正的闭包，但可以用结构体模拟

                                          ## #问题 3：如何在 C 中实现类似 JavaScript 的 Promise？ * *
                                          提示： * *使用回调函数链和状态机

                                                   ## 📖 下一课预告

                                                       **第 5 课：文件操作与序列化 ** 📁 -
        文件 I / O 操作 - 二进制文件处理 - 结构体序列化 / 反序列化 - 实现简单的数据库

        -- -

        ## 🏆 学习成果检验

            完成本课后，你应该能够： - ✅ 熟练声明和使用函数指针 - ✅ 理解并实现回调机制 - ✅ 使用 VTable 模拟面向对象多态 - ✅ 实现策略模式、观察者模式等设计模式 - ✅ 理解函数指针在系统编程中的应用

                                                                                                                                                                             * *
                                                                                                                                                                         下一步： * *完成所有练习后，你将掌握 C 语言最强大的抽象能力！🚀
