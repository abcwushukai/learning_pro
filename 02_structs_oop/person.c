/*
 * person.c - Person "类" 的实现
 *
 * 这里定义了 Person 结构体的实际内容和所有方法的实现
 */

#include "person.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ============ 私有结构体定义 ============
// 这个定义只在 .c 文件中，外部无法直接访问成员（封装）

struct Person {
    char* name;      // 动态分配的姓名
    int age;         // 年龄
};

// ============ 构造函数 ============

Person* Person_create(const char* name, int age) {
    // 参数验证
    if (name == NULL || age < 0) {
        fprintf(stderr, "Error: Invalid parameters\n");
        return NULL;
    }

    // 分配内存（类似 new）
    Person* self = (Person*)malloc(sizeof(Person));
    if (self == NULL) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        return NULL;
    }

    // 初始化成员
    self->name = strdup(name);  // 复制字符串
    if (self->name == NULL) {
        free(self);
        return NULL;
    }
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

    // 释放动态分配的内存
    free(self->name);
    free(self);
}

// ============ Getter 方法 ============
const char* Person_getName(const Person* self) {

    if (self == NULL) {
        return NULL;
    }
    return self->name;
}

int Person_getAge(const Person* self) {
    if (self == NULL) {
        return -1;
    }
    return self->age;
}

// ============ Setter 方法 ============

void Person_setName(Person* self, const char* name) {
    if (self == NULL || name == NULL) {
        return;
    }

    // 释放旧名字，分配新名字
    free(self->name);
    self->name = strdup(name);
}

void Person_setAge(Person* self, int age) {
    if (self == NULL || age < 0) {
        return;
    }
    self->age = age;
}

// ============ 行为方法 ============

void Person_introduce(const Person* self) {
    if (self == NULL) {
        return;
    }

    printf("你好！我叫 %s，今年 %d 岁。\n",
           self->name, self->age);
}

void Person_haveBirthday(Person* self) {
    if (self == NULL) {
        return;
    }

    self->age++;
    printf("🎂 %s 过生日了！现在 %d 岁。\n",
           self->name, self->age);
}
