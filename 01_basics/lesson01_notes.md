# 第 1 课：Hello World 🌍

## 🎯 学习目标

- 理解 C 程序的基本结构
- 学会编译和运行 C 程序
- 认识基本的函数和语句

## 📝 代码解析

### 1. `#include <stdio.h>`
- 这是**预处理器指令**
- `stdio.h` = Standard Input/Output Header（标准输入输出头文件）
- 包含了 `printf()` 等函数的声明

### 2. `int main()`
- **main 函数**是程序的入口点
- 每个 C 程序必须有且只有一个 main 函数
- `int` 表示函数返回一个整数

### 3. `printf()`
- 用于输出文本到终端
- `\n` 是换行符

### 4. `return 0;`
- 返回 0 给操作系统，表示程序成功执行
- 非零值通常表示错误

## 🔨 动手实践

### 步骤 1：编译程序
```bash
cd learning_pro/01_basics
gcc hello.c -o hello
```

### 步骤 2：运行程序
```bash
./hello
```

### 预期输出：
```
Hello, World!
欢迎来到 C 语言的世界！
```

## 💡 小练习

试着修改程序，让它输出：
1. 你的名字
2. 今天的日期
3. 你的学习目标

## ❓ 思考题

1. 如果删除 `#include <stdio.h>` 会发生什么？
2. `return 0;` 可以改成 `return 1;` 吗？会有什么区别？
3. 能写多个 `printf()` 吗？

---

**下一课预告**：变量和数据类型 📦
