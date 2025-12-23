# 第 1 课：结构体与封装思想 📦

## 🎯 核心概念

用 C 语言实现面向对象的**封装（Encapsulation）**：
1. 数据和操作数据的函数绑定在一起
2. 隐藏内部实现细节
3. 通过公共接口访问对象

## 📚 关键设计模式

### 1. 不透明指针（Opaque Pointer）

```c
// person.h - 只声明，不定义
typedef struct Person Person;

// person.c - 实际定义
struct Person {
    char* name;
    int age;
};
```

**优势：**
- ✅ 外部代码无法直接访问成员（封装）
- ✅ 修改内部实现不影响接口
- ✅ 类似 C++ 的 private 成员

### 2. 构造/析构模式

```c
// 构造函数：分配和初始化
Person* Person_create(const char* name, int age);

// 析构函数：清理和释放
void Person_destroy(Person* self);
```

**命名约定：**
- `ClassName_methodName` 避免命名冲突
- 第一个参数通常是 `self` 或 `this`（类似 Python）

### 3. 头文件与实现分离

| 文件 | 内容 | 作用 |
|------|------|------|
| `person.h` | 接口声明 | 公共 API（类似 C++ 的 .h） |
| `person.c` | 实现细节 | 私有实现（类似 C++ 的 .cpp） |

## 🔍 代码对比：C vs C++

### C++ 版本：
```cpp
class Person {
private:
    std::string name;
    int age;

public:
    Person(const std::string& name, int age);
    ~Person();

    void introduce() const;
    void haveBirthday();
};
```

### C 版本：
```c
// person.h
typedef struct Person Person;

Person* Person_create(const char* name, int age);
void Person_destroy(Person* self);
void Person_introduce(const Person* self);
void Person_haveBirthday(Person* self);

// person.c
struct Person {
    char* name;
    int age;
};
```

## 🛠️ 实践练习

### 编译和运行：

```bash
cd 02_structs_oop

# 方式 1：使用 Makefile
make
./person_demo

# 方式 2：手动编译
gcc -Wall -g main.c person.c -o person_demo
./person_demo

# 清理
make clean
```

### 预期输出：
```
========== C 语言 OOP 演示：Person 类 ==========

[DEBUG] Person created: 张三, age 25
[DEBUG] Person created: 李四, age 30

你好！我叫 张三，今年 25 岁。
你好！我叫 李四，今年 30 岁。
...
```

## 💡 进阶思考

### 1. 内存管理
**问题：** 为什么需要 `Person_destroy()`？
**答案：** C 没有垃圾回收，必须手动释放 `malloc` 分配的内存，否则会内存泄漏。

### 2. const 正确性
```c
const char* Person_getName(const Person* self);
//           ^--- 返回值不可修改
//                              ^--- 方法不修改对象
```

### 3. 错误处理
```c
Person* p = Person_create("name", 25);
if (p == NULL) {
    // 处理创建失败
}
```

## 🎯 作业挑战

### 任务 1：扩展 Person 类
添加以下功能：
1. 添加 `email` 字段
2. 实现 `Person_getEmail()` 和 `Person_setEmail()`
3. 在 `introduce()` 中显示邮箱

### 任务 2：创建新类
模仿 Person 实现一个 `BankAccount` 类：
- 数据：账户号、余额
- 方法：存款、取款、查询余额、打印账单

### 任务 3：思考
1. 如果 Person 结构体定义在 `.h` 文件中会有什么问题？
2. 为什么用 `strdup()` 而不是直接赋值指针？
3. 如何防止用户直接 `free(person)` 导致内存泄漏？

## 📖 下一课预告

**第 2 课：指针与动态内存管理** 🔗
- 深入理解指针
- 手动内存管理的最佳实践
- 避免内存泄漏和悬空指针
- 智能指针模式（引用计数）

---

## 🤔 课后讨论

完成练习后，告诉我：
1. 你对哪个概念还有疑问？
2. 你觉得这种封装方式的优缺点是什么？
3. 准备好进入指针的世界了吗？😄
