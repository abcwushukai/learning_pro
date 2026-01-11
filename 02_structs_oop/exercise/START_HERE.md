# 🚀 快速开始挖空练习

## 📂 练习结构

```
02_structs_oop/
├── person.h              ← 📖 完整参考代码
├── person.c              ← 📖 完整参考代码
├── main.c                ← 📖 完整参考代码
├── README.md             ← 📚 详细教程
│
└── exercise/             ← 🎯 你的练习区
    ├── EXERCISE_GUIDE.md ← 📋 练习指导（先读这个！）
    ├── person.h          ← ✏️ 待填空（7个TODO）
    ├── person.c          ← ✏️ 待填空（13个TODO）
    ├── main.c            ← ✏️ 待填空（6个TODO）
    ├── Makefile          ← 🔨 编译脚本
    │
    └── answer/
        └── ANSWERS.md    ← 💡 答案（卡住时查看）
```

---

## 🎯 开始练习

### 第一步：进入练习目录
```bash
cd exercise/
```

### 第二步：阅读指导
```bash
cat EXERCISE_GUIDE.md
# 或者用编辑器打开
```

### 第三步：开始填空
按顺序编辑：
1. `person.h` - 接口声明
2. `person.c` - 实现代码
3. `main.c` - 测试代码

### 第四步：编译测试
```bash
# 使用 Makefile
make

# 或手动编译
gcc -Wall -g main.c person.c -o person_demo

# 运行
./person_demo
```

### 第五步：验证输出
预期输出：
```
========== C 语言 OOP 演示：Person 类 ==========

[DEBUG] Person created: 张三, age 25
[DEBUG] Person created: 李四, age 30

你好！我叫 张三，今年 25 岁。
你好！我叫 李四，今年 30 岁。

通过 Getter 访问：
  张三 的年龄是 25
  李四 的年龄是 30

修改 张三 的名字为 '王五'
你好！我叫 王五，今年 25 岁。

🎂 王五 过生日了！现在 26 岁。
🎂 王五 过生日了！现在 27 岁。
🎂 李四 过生日了！现在 31 岁。

清理资源：
[DEBUG] Destroying person: 王五
[DEBUG] Destroying person: 李四

========== 程序结束 ==========
```

---

## 📊 练习难度分布

| 文件 | TODO数量 | 难度 | 说明 |
|------|---------|------|------|
| person.h | 7 | ⭐⭐ | 函数声明，熟悉接口设计 |
| person.c | 13 | ⭐⭐⭐⭐ | 实现细节，涉及内存管理 |
| main.c | 6 | ⭐⭐ | 函数调用，理解使用方式 |

---

## 💡 提示策略

### 🟢 第一次尝试
- 不看答案，独立完成
- 遇到困难先看上级目录的完整代码
- 使用编译器错误信息定位问题

### 🟡 第二次尝试
- 查看 `EXERCISE_GUIDE.md` 的详细提示
- 对比上级目录的代码
- 理解每个部分的设计意图

### 🔴 最后求助
- 查看 `answer/ANSWERS.md`
- 理解答案后，重新独立写一遍
- 确保理解每一行代码的含义

---

## ✅ 完成检查清单

完成练习后，确保你能回答：

- [ ] 什么是不透明指针？为什么要用它？
- [ ] 为什么需要 `Person_destroy()`？
- [ ] `malloc` 和 `free` 的配对原则
- [ ] `strdup` 的作用和必要性
- [ ] `const` 修饰符的三种用法
- [ ] 如何避免内存泄漏？
- [ ] C语言OOP的优缺点

---

## 🎓 学习时间估算

- **快速完成**：30分钟（有编程经验）
- **正常完成**：1小时（C语言基础扎实）
- **仔细学习**：2小时（含代码理解和实验）

---

## 🆘 遇到问题？

### 编译错误
```bash
# 查看详细错误
gcc -Wall -Wextra -g main.c person.c -o person_demo
```

### 运行错误
```bash
# 使用调试器
lldb person_demo
# 或
gdb person_demo
```

### 内存泄漏
```bash
# macOS
leaks --atExit -- ./person_demo

# Linux
valgrind --leak-check=full ./person_demo
```

---

## 🚀 准备好了吗？

```bash
cd exercise/
open EXERCISE_GUIDE.md  # macOS
# 或
xdg-open EXERCISE_GUIDE.md  # Linux
# 或直接用编辑器打开
```

**祝你学习愉快！💪**

有任何问题随时问我！😊
