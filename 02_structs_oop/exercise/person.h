/*
 * person.h - Person "类" 的接口定义（挖空练习版）
 *
 * 📝 练习任务：补全所有标记为 TODO 的部分
 */

#ifndef PERSON_H
#define PERSON_H

#include <stddef.h>

// TODO 1: 使用 typedef 创建不透明指针
// 提示：typedef struct Person ______;
// 你的代码：
typedef struct Person Person;

// ============ 构造函数和析构函数 ============

/**
 * TODO 2: 声明构造函数
 * 函数名：Person_create
 * 参数：const char* name, int age
 * 返回值：Person*
 */
// 你的代码：
Person *Person_create(const char *name, int age);

/**
 * TODO 3: 声明析构函数
 * 函数名：Person_destroy
 * 参数：Person* self
 * 返回值：void
 */
// 你的代码：
void Person_destroy(Person *self);
// ============ Getter 方法 ============

/**
 * TODO 4: 声明 getName 方法
 * 提示：返回 const char*，参数是 const Person* self
 */
// 你的代码：
const char *Person_getName(const Person *self);

/**
 * TODO 5: 声明 getAge 方法
 * 提示：返回 int，参数是 const Person* self
 */
// 你的代码：
int Person_getAge(const Person *self);

// ============ Setter 方法 ============

void Person_setName(Person *self, const char *name);
void Person_setAge(Person *self, int age);

// ============ 行为方法 ============

/**
 * TODO 6: 声明 introduce 方法
 * 提示：void 返回值，const Person* self 参数
 */
// 你的代码：
void Person_introduce(const Person *self);

/**
 * TODO 7: 声明 haveBirthday 方法
 * 提示：void 返回值，Person* self 参数（注意不是 const）
 */
// 你的代码：
void Person_haveBirthday(Person *self);

#endif // PERSON_H
