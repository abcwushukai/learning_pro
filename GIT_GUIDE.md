# Git 项目管理指南 📚

## ✅ Git 环境已配置完成

### 当前配置：
- **Git 版本**: 2.39.5 (Apple Git-154)
- **用户名**: abcwushukai
- **邮箱**: abc680501@163.com
- **仓库**: 已初始化（/Users/daniel/my_project/learning_pro）
- **.gitignore**: 已创建（自动忽略编译产物）

---

## 🎯 Git 基础操作流程

### 1. 查看当前状态
```bash
git status
```

### 2. 添加文件到暂存区
```bash
# 添加所有文件
git add .

# 添加特定文件
git add README.md
git add 02_structs_oop/*.c
```

### 3. 提交更改
```bash
git commit -m "提交说明"

# 示例
git commit -m "feat: 完成第1课-结构体与封装"
git commit -m "docs: 更新学习笔记"
git commit -m "fix: 修复内存泄漏问题"
```

### 4. 查看提交历史
```bash
git log
git log --oneline          # 简洁模式
git log --graph --oneline  # 图形化显示
```

### 5. 查看文件差异
```bash
git diff              # 查看未暂存的修改
git diff --cached     # 查看已暂存的修改
```

---

## 🌿 分支管理

### 创建和切换分支
```bash
# 创建新分支
git branch lesson02

# 切换分支
git checkout lesson02

# 创建并切换（推荐）
git checkout -b lesson02
```

### 合并分支
```bash
# 切换到主分支
git checkout main

# 合并其他分支
git merge lesson02
```

---

## 📝 提交规范（推荐）

使用 **Conventional Commits** 规范：

```
<类型>: <简短描述>

[可选的详细说明]
```

### 常用类型：
- `feat`: 新功能
- `fix`: 修复 bug
- `docs`: 文档更新
- `refactor`: 代码重构
- `test`: 测试相关
- `chore`: 构建/工具配置

### 示例：
```bash
git commit -m "feat: 实现 Person 类的基本封装"
git commit -m "fix: 修复 Person_destroy 的内存泄漏"
git commit -m "docs: 添加指针学习笔记"
git commit -m "refactor: 优化 Makefile 编译流程"
```

---

## 🚀 快速开始

### 第一次提交（初始化项目）
```bash
cd /Users/daniel/my_project/learning_pro

# 1. 查看状态
git status

# 2. 添加所有文件
git add .

# 3. 提交
git commit -m "chore: 初始化 C 语言 OOP 学习项目"
```

### 日常学习提交流程
```bash
# 完成一个课程后
git add 02_structs_oop/
git commit -m "feat: 完成第1课-结构体与封装"

# 修改代码后
git add .
git commit -m "refactor: 优化 Person 类的错误处理"

# 添加笔记后
git add README.md
git commit -m "docs: 更新学习进度和笔记"
```

---

## 🔧 常用技巧

### 撤销操作
```bash
# 撤销工作区的修改
git checkout -- <file>

# 撤销暂存区的修改
git reset HEAD <file>

# 撤销最后一次提交（保留修改）
git reset --soft HEAD^

# 撤销最后一次提交（丢弃修改）
git reset --hard HEAD^
```

### 查看某个文件的历史
```bash
git log -- person.c
git log -p -- person.c  # 显示每次的具体修改
```

---

## 📊 .gitignore 说明

已为您配置的忽略规则：
- ✅ 编译产物（*.o, *.out, *_demo 等）
- ✅ 系统文件（.DS_Store）
- ✅ IDE 配置（.vscode/）
- ✅ 临时文件（*.tmp, *.bak）

**只会跟踪源代码和文档，不会跟踪编译后的可执行文件。**

---

## 💡 学习建议

### 每完成一个里程碑就提交：
- ✅ 完成一个课程
- ✅ 实现一个功能
- ✅ 修复一个 bug
- ✅ 添加笔记和文档

### 提交前检查：
```bash
git status    # 查看修改了什么
git diff      # 查看具体改动
git add .     # 添加所有修改
git status    # 再次确认
git commit -m "..."  # 提交
```

---

## 🎓 下一步

准备好进行第一次提交了吗？运行：

```bash
cd /Users/daniel/my_project/learning_pro
git add .
git commit -m "chore: 初始化 C 语言 OOP 学习项目

- 创建学习目录结构
- 完成第1课：结构体与封装
- 实现 Person 类示例"
```

或者告诉我，我来帮您执行！
