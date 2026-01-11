/*
 * main.c - 测试 Person "类"
 *
 * 演示如何使用面向对象风格的 C 代码
 */

#include "person.h"
#include <stdio.h>

int main()
{
    printf("========== C 语言 OOP 演示：Person 类 ==========\n\n");

    // ===== 1. 创建对象（类似 new Person()） =====
    Person *p1 = Person_create("张三", 25);
    Person *p2 = Person_create("李四", 30);

    if (p1 == NULL || p2 == NULL)
    {
        fprintf(stderr, "对象创建失败！\n");
        return 1;
    }

    printf("\n");

    // ===== 2. 调用方法 =====
    Person_introduce(p1);
    Person_introduce(p2);

    printf("\n");

    // ===== 3. 使用 Getter =====
    printf("通过 Getter 访问：\n");
    printf("  %s 的年龄是 %d\n", Person_getName(p1), Person_getAge(p1));
    printf("  %s 的年龄是 %d\n", Person_getName(p2), Person_getAge(p2));

    printf("\n");

    // ===== 4. 使用 Setter =====
    printf("修改 %s 的名字为 '王五'\n", Person_getName(p1));
    Person_setName(p1, "王五");
    Person_introduce(p1);

    printf("\n");

    // ===== 5. 调用行为方法 =====
    Person_haveBirthday(p1);
    Person_haveBirthday(p1);
    Person_haveBirthday(p2);

    printf("\n");

    // ===== 6. 销毁对象（类似 delete） =====
    printf("清理资源：\n");
    Person_destroy(p1);
    Person_destroy(p2);

    printf("\n========== 程序结束 ==========\n");
    return 0;
}
