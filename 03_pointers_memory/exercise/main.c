/*
 * main.c - 练习测试程序
 *
 * 测试所有练习的实现
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ========== 练习 1：字符串工具函数 ==========

char *my_strdup(const char *str)
{
    // TODO: 实现字符串复制

    return NULL;
}

char *my_strcat(const char *str1, const char *str2)
{
    // TODO: 实现字符串拼接
    return NULL;
}

void my_strrev(char *str)
{
    // TODO: 实现字符串反转
}

// ========== 练习 2：链表 ==========

typedef struct Node
{
    int data;
    struct Node *next;
} Node;

Node *Node_create(int data)
{
    // TODO: 实现节点创建
    return NULL;
}

void List_prepend(Node **head, int data)
{
    // TODO: 实现头部插入
}

void List_append(Node **head, int data)
{
    // TODO: 实现尾部插入
}

void List_print(Node *head)
{
    // TODO: 实现打印链表
}

void List_destroy(Node **head)
{
    // TODO: 实现销毁链表
}

// ========== 测试函数 ==========

void test_string_utils(void)
{
    printf("\n========== 测试练习 1：字符串工具 ==========\n\n");

    // 测试 strdup
    char *str1 = my_strdup("Hello");
    if (str1)
    {
        printf("my_strdup(\"Hello\") = \"%s\"\n", str1);
        free(str1);
    }

    // 测试 strcat
    char *str2 = my_strcat("Hello", " World");
    if (str2)
    {
        printf("my_strcat(\"Hello\", \" World\") = \"%s\"\n", str2);
        free(str2);
    }

    // 测试 strrev
    char str3[] = "abcdef";
    printf("原字符串：%s\n", str3);
    my_strrev(str3);
    printf("反转后：%s\n", str3);
}

void test_linked_list(void)
{
    printf("\n========== 测试练习 2：链表 ==========\n\n");

    Node *list = NULL;

    // 添加元素
    printf("添加元素：10, 20, 30\n");
    List_append(&list, 10);
    List_append(&list, 20);
    List_append(&list, 30);

    // 打印链表
    printf("链表内容：");
    List_print(list);

    // 清理
    List_destroy(&list);
    printf("链表已销毁\n");
}

// ========== 主函数 ==========

int main()
{
    printf("╔════════════════════════════════════════════╗\n");
    printf("║        指针与内存管理练习测试              ║\n");
    printf("╚════════════════════════════════════════════╝\n");

    test_string_utils();
    test_linked_list();

    printf("\n╔════════════════════════════════════════════╗\n");
    printf("║           测试完成！                       ║\n");
    printf("╚════════════════════════════════════════════╝\n\n");

    return 0;
}
