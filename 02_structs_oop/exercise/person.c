/*
 * person.c - Person "类" 的实现（挖空练习版）
 *
 * 📝 练习任务：补全所有标记为 TODO 的部分
 */

#include "person.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ============ 私有结构体定义 ============

/**
 * TODO 8: 定义 Person 结构体
 * 成员：char* name 和 int age
 */
// 你的代码：
struct Person {
    // 在这里添加成员变量
    char* name;
    int age;
};


// ============ 构造函数 ============

Person* Person_create(const char* name, int age) {
    // TODO 9: 参数验证
    // 提示：如果 name == NULL 或 age < 0，打印错误并返回 NULL
    // 你的代码：


    // TODO 10: 分配内存
    // 提示：使用 malloc(sizeof(Person))，记得转换类型
    // 你的代码：
    Person* self = (Person *)malloc(sizeof(Person));

    if (self == NULL) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        return NULL;
    }

    // TODO 11: 初始化 name 成员
    // 提示：使用 strdup(name) 复制字符串
    // 你的代码：
    self->name = strdup(name);

    if (self->name == NULL) {
        free(self);
        return NULL;
    }

    // TODO 12: 初始化 age 成员
    // 你的代码：
    self->age = age;

    printf("[DEBUG] Person created: %s, age %d\n", name, age);
    return self;
}

// ============ 析构函数 ============

void Person_destroy(Person* self) {
    if (self == NULL) {
        return;
    }

    printf("[DEBUG] Destroying person: %s\n", self->name);

    // TODO 13: 释放内存
    // 提示：先释放 name，再释放 self
    // 你的代码：
    free(self->name);
    free(self);
}

// ============ Getter 方法 ============

const char* Person_getName(const Person* self) {
    // TODO 14: 空指针检查
    if (self == NULL) {
        return NULL;
    }

    // TODO 15: 返回 name
    // 你的代码：
    return self->name;
}

int Person_getAge(const Person* self) {
    // TODO 16: 补全这个函数
    // 提示：参考 Person_getName 的实现
    // 你的代码：
    if (self == NULL)
    {
        return NULL;
    }
    return self->age;
    
}

// ============ Setter 方法 ============

void Person_setName(Person* self, const char* name) {
    if (self == NULL || name == NULL) {
        return;
    }

    // TODO 17: 释放旧名字并分配新名字
    // 提示：先 free(self->name)，再 strdup(name)
    // 你的代码：
    free(self->name);
    self->name = strdup(name);
}

void Person_setAge(Person* self, int age) {
    // TODO 18: 补全这个函数
    // 提示：需要参数验证和赋值
    // 你的代码：
    if (self == NULL)
    {
        return NULL;
    }
    self->age = age;
    
}

// ============ 行为方法 ============

void Person_introduce(const Person* self) {
    if (self == NULL) {
        return;
    }

    // TODO 19: 打印自我介绍
    // 格式："你好！我叫 XXX，今年 XX 岁。\n"
    // 提示：使用 printf，访问 self->name 和 self->age
    // 你的代码：
    printf("你好！我叫%s, 今天%d岁。\n", self->name, self->age);
}

void Person_haveBirthday(Person* self) {
    // TODO 20: 补全生日方法
    // 要求：
    // 1. 空指针检查
    // 2. 年龄加1
    // 3. 打印："🎂 XXX 过生日了！现在 XX 岁。\n"
    // 你的代码：
    if (self == NULL)
    {
        return NULL;
    }
    self->age += 1;
    printf("🎂 %s过生日了!现在 %d 岁。\n", self->name, self->age);
    
}
