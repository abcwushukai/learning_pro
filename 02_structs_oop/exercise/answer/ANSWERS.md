# 📝 挖空练习答案

## ⚠️ 使用说明

**请先独立完成练习！**

只有在遇到困难时才查看答案。

---

## person.h 答案

### TODO 1: 不透明指针
```c
typedef struct Person Person;
```

### TODO 2: 构造函数声明
```c
Person* Person_create(const char* name, int age);
```

### TODO 3: 析构函数声明
```c
void Person_destroy(Person* self);
```

### TODO 4: getName 声明
```c
const char* Person_getName(const Person* self);
```

### TODO 5: getAge 声明
```c
int Person_getAge(const Person* self);
```

### TODO 6: introduce 声明
```c
void Person_introduce(const Person* self);
```

### TODO 7: haveBirthday 声明
```c
void Person_haveBirthday(Person* self);
```

---

## person.c 答案

### TODO 8: 结构体定义
```c
struct Person {
    char* name;
    int age;
};
```

### TODO 9: 参数验证
```c
if (name == NULL || age < 0) {
    fprintf(stderr, "Error: Invalid parameters\n");
    return NULL;
}
```

### TODO 10: 分配内存
```c
Person* self = (Person*)malloc(sizeof(Person));
```

### TODO 11: 初始化 name
```c
self->name = strdup(name);
```

### TODO 12: 初始化 age
```c
self->age = age;
```

### TODO 13: 释放内存
```c
free(self->name);
free(self);
```

### TODO 14: 空指针检查
```c
if (self == NULL) {
    return NULL;
}
```

### TODO 15: 返回 name
```c
return self->name;
```

### TODO 16: getAge 完整实现
```c
int Person_getAge(const Person* self) {
    if (self == NULL) {
        return -1;
    }
    return self->age;
}
```

### TODO 17: setName 实现
```c
free(self->name);
self->name = strdup(name);
```

### TODO 18: setAge 完整实现
```c
void Person_setAge(Person* self, int age) {
    if (self == NULL || age < 0) {
        return;
    }
    self->age = age;
}
```

### TODO 19: introduce 实现
```c
printf("你好！我叫 %s，今年 %d 岁。\n",
       self->name, self->age);
```

### TODO 20: haveBirthday 完整实现
```c
void Person_haveBirthday(Person* self) {
    if (self == NULL) {
        return;
    }

    self->age++;
    printf("🎂 %s 过生日了！现在 %d 岁。\n",
           self->name, self->age);
}
```

---

## main.c 答案

### TODO 21: 创建对象
```c
Person* p1 = Person_create("张三", 25);
Person* p2 = Person_create("李四", 30);
```

### TODO 22: 调用 introduce
```c
Person_introduce(p1);
Person_introduce(p2);
```

### TODO 23: 使用 Getter
```c
printf("  %s 的年龄是 %d\n", Person_getName(p1), Person_getAge(p1));
printf("  %s 的年龄是 %d\n", Person_getName(p2), Person_getAge(p2));
```

### TODO 24: 使用 Setter
```c
Person_setName(p1, "王五");
```

### TODO 25: 过生日
```c
Person_haveBirthday(p1);
Person_haveBirthday(p1);
Person_haveBirthday(p2);
```

### TODO 26: 销毁对象
```c
Person_destroy(p1);
Person_destroy(p2);
```

---

## 🎯 关键知识点总结

### 1. 不透明指针的意义
```c
// 头文件：只声明，不定义
typedef struct Person Person;

// 实现文件：实际定义
struct Person {
    char* name;
    int age;
};
```
**作用：** 外部无法访问 `p->name`，强制使用 `Person_getName(p)`

### 2. 内存管理三原则
1. **分配**：`malloc` / `strdup`
2. **使用**：访问成员
3. **释放**：`free`（先成员，后对象）

### 3. const 修饰符
```c
const char* Person_getName(const Person* self);
//     ↑ 返回的字符串不可修改
//                              ↑ 方法不修改对象
```

### 4. 命名规范
```c
ClassName_methodName
Person_create
Person_getName
Person_introduce
```

### 5. 完整生命周期
```c
// 1. 创建
Person* p = Person_create("name", 25);

// 2. 使用
Person_introduce(p);
Person_setAge(p, 26);

// 3. 销毁
Person_destroy(p);
```

---

## 🏆 完整代码

完整的参考实现在上级目录：
```bash
cd ..
ls -l
# person.h
# person.c
# main.c
```

---

**恭喜完成练习！🎉**

你现在掌握了C语言OOP的核心技术！
