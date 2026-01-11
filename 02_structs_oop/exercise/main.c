/*
 * main.c - 测试程序（挖空练习版）
 *
 * 📝 练习任务：补全所有标记为 TODO 的部分
 */

#include "person.h"
#include <stdio.h>

int main()
{
    printf("========== C 语言 OOP 演示：Person 类 ==========\n\n");

    // ===== TODO 21: 创建两个 Person 对象 =====
    // 提示：使用 Person_create()
    // 对象1：张三，25岁
    // 对象2：李四，30岁
    // 你的代码：
    Person *p1 = Person_create("张三", 25);
    Person *p2 = Person_create("李四", 30);

    // 错误检查
    if (p1 == NULL || p2 == NULL)
    {
        fprintf(stderr, "对象创建失败！\n");
        return 1;
    }

    printf("\n");

    // ===== TODO 22: 调用 introduce 方法 =====
    // 提示：Person_introduce(p1)
    // 你的代码：
    Person_introduce(p1);

    printf("\n");

    // ===== TODO 23: 使用 Getter 获取并打印信息 =====
    // 格式："通过 Getter 访问：\n"
    //       "  XXX 的年龄是 XX\n"
    printf("通过 Getter 访问：\n");
    // 你的代码：
    printf("%s 的年龄是 %d:\n", Person_getName(p1), Person_getAge(p1));

    printf("\n");

    // ===== TODO 24: 使用 Setter 修改 p1 的名字为 "王五" =====
    // 你的代码：
    Person_setName(p1, "王五");

    // 验证修改结果
    Person_introduce(p1);

    printf("\n");

    // ===== TODO 25: 让两个对象都过生日 =====
    // p1 过两次生日，p2 过一次生日
    // 你的代码：
    Person_haveBirthday(p1);
    Person_haveBirthday(p1);
    Person_haveBirthday(p2);

    printf("\n");

    // ===== TODO 26: 销毁对象 =====
    // 提示：使用 Person_destroy()
    printf("清理资源：\n");
    // 你的代码：
    Person_destroy(p1);
    Person_destroy(p2);

    printf("\n========== 程序结束 ==========\n");
    return 0;
}
