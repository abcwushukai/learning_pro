/*
 * person.h - Person "类" 的接口定义
 *
 * 这个头文件定义了 Person 的公共接口（类似 C++ 的类声明）
 * 注意：我们只暴露必要的接口，隐藏实现细节
 */

#ifndef PERSON_H
#define PERSON_H

#include <stddef.h>  // for size_t

// 前向声明：隐藏内部实现（类似 private）
typedef struct Person Person;

// ============ 构造函数和析构函数 ============

/**
 * 创建一个新的 Person 对象（类似构造函数）
 * @param name 姓名
 * @param age 年龄
 * @return Person 指针，失败返回 NULL
 */
Person* Person_create(const char* name, int age);

/**
 * 销毁 Person 对象并释放内存（类似析构函数）
 * @param self Person 对象指针
 */
void Person_destroy(Person* self);

// ============ Getter 方法 ============

const char* Person_getName(const Person* self);
int Person_getAge(const Person* self);

// ============ Setter 方法 ============

void Person_setName(Person* self, const char* name);
void Person_setAge(Person* self, int age);

// ============ 行为方法 ============

/**
 * 让 Person 介绍自己
 */
void Person_introduce(const Person* self);

/**
 * 过一年，年龄增长
 */
void Person_haveBirthday(Person* self);

#endif // PERSON_H
