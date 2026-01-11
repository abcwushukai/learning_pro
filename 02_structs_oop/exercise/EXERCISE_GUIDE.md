# 🎯 02_structs_oop 挖空练习

## 📋 练习概览

**目标：** 通过填空练习，掌握C语言面向对象封装技术

**文件：**
- `person.h` - 7个TODO（接口声明）
- `person.c` - 13个TODO（实现细节）
- `main.c` - 6个TODO（使用示例）

**总计：26个填空题**

---

## 📚 知识点检查清单

在开始之前，确保你理解：

- [ ] 什么是不透明指针（Opaque Pointer）
- [ ] `typedef` 的作用
- [ ] `malloc` 和 `free` 的用法
- [ ] `strdup` 的作用
- [ ] `const` 修饰符的含义
- [ ] 结构体成员访问（`->` 运算符）
- [ ] 函数声明 vs 函数定义

---

## 🎓 练习步骤

### 第一步：阅读原始代码
```bash
# 回到上级目录查看完整实现
cd ..
cat person.h
cat person.c
cat main.c
```

### 第二步：开始填空
```bash
cd exercise/
# 用你喜欢的编辑器打开文件
```

**建议顺序：**
1. 先完成 `person.h`（TODO 1-7）
2. 再完成 `person.c`（TODO 8-20）
3. 最后完成 `main.c`（TODO 21-26）

### 第三步：编译测试
```bash
# 编译
gcc -Wall -g main.c person.c -o person_demo

# 运行
./person_demo
```

### 第四步：对比输出
预期输出应该与上级目录的完整版一致！

---

## 💡 每个TODO的提示

### person.h 部分

**TODO 1: 不透明指针**
```c
typedef struct Person Person;
```

**TODO 2-3: 构造/析构函数声明**
- 返回值类型在函数名前
- 参数列表在括号中
- 记得加分号

**TODO 4-7: 方法声明**
- 注意 `const` 修饰符的位置
- Getter 不修改对象 → `const Person* self`
- Setter 要修改对象 → `Person* self`

---

### person.c 部分

**TODO 8: 结构体定义**
```c
struct Person {
    char* name;
    int age;
};
```

**TODO 9: 参数验证**
```c
if (name == NULL || age < 0) {
    // ...返回 NULL
}
```

**TODO 10: malloc**
```c
Person* self = (Person*)malloc(sizeof(Person));
```

**TODO 11: strdup**
```c
self->name = strdup(name);
```
**为什么不直接赋值？** → 因为需要复制字符串，避免悬空指针

**TODO 13: 释放内存顺序**
先释放成员，再释放对象本身！

**TODO 17: 更新字符串**
先 `free` 旧的，再 `strdup` 新的

**TODO 19-20: printf 格式化**
使用 `%s` 和 `%d` 占位符

---

### main.c 部分

**TODO 21: 创建对象**
```c
Person* p1 = Person_create("张三", 25);
```

**TODO 22-26: 方法调用**
所有方法都需要传入对象指针作为第一个参数！

---

## 🔍 常见错误

### ❌ 错误1：忘记加星号
```c
Person p1 = Person_create(...);  // 错误！
Person* p1 = Person_create(...); // 正确
```

### ❌ 错误2：直接访问成员
```c
printf("%s", p1->name);  // 错误！结构体定义不可见
printf("%s", Person_getName(p1));  // 正确
```

### ❌ 错误3：忘记释放内存
```c
// 程序结束前必须调用
Person_destroy(p1);
Person_destroy(p2);
```

### ❌ 错误4：释放顺序错误
```c
// 错误！
free(self);
free(self->name);  // self 已经被释放，访问非法

// 正确
free(self->name);
free(self);
```

---

## 🎯 验证标准

### 编译时
- [ ] 无警告（使用 `-Wall`）
- [ ] 无错误

### 运行时
- [ ] 输出与完整版一致
- [ ] 无内存泄漏（可用 `valgrind` 检查）

### 检查内存泄漏
```bash
# macOS
leaks --atExit -- ./person_demo

# Linux
valgrind --leak-check=full ./person_demo
```

---

## 🏆 进阶挑战

完成基础练习后，尝试：

### 挑战1：添加新字段
在 Person 中添加 `email` 字段：
1. 修改结构体定义
2. 添加 getter/setter
3. 更新 `introduce()` 显示邮箱
4. 在 `Person_destroy()` 中释放邮箱内存

### 挑战2：错误处理增强
为 `Person_setAge()` 添加范围验证：
- 年龄必须在 0-150 之间
- 超出范围打印错误信息

### 挑战3：创建新类
模仿 Person 实现 `BankAccount` 类：
```c
BankAccount* acc = BankAccount_create("6222021234567890", 1000.0);
BankAccount_deposit(acc, 500.0);
BankAccount_withdraw(acc, 200.0);
BankAccount_printStatement(acc);
BankAccount_destroy(acc);
```

---

## 📖 答案位置

如果卡住了，可以参考：
- `answer/` 目录（我会创建答案文件）
- 上级目录的完整实现

---

## ✅ 完成标志

当你能回答以下问题时，说明你掌握了：

1. **为什么要用不透明指针？**
   → 封装实现细节，允许修改结构体而不破坏接口

2. **为什么需要 `Person_destroy()`？**
   → C 没有垃圾回收，必须手动释放 `malloc` 的内存

3. **`strdup` 做了什么？**
   → 复制字符串到新内存，避免悬空指针

4. **`const Person* self` 的含义？**
   → self 指向的对象不会被修改（只读方法）

5. **如何避免内存泄漏？**
   → 每个 `malloc/strdup` 都要对应一个 `free`

---

## 🤔 需要帮助？

如果遇到困难：
1. 先查看上级目录的完整代码
2. 阅读 README.md 的详细讲解
3. 使用编译器错误信息定位问题
4. 随时问我！😊

**加油！完成这个练习后，你会对C语言的OOP有深刻理解！** 💪
