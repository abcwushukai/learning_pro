/*
 * solution.c - 练习参考答案
 *
 * 注意：先独立完成练习，再参考此答案！
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ========== 练习 1：字符串工具函数 ==========

/**
 * 复制字符串（类似 strdup）
 */
char* my_strdup(const char* str)
{
    if (str == NULL)
    {
        return NULL;
    }

    size_t len = strlen(str) + 1;  // 包括 \0
    char* new_str = (char*)malloc(len);

    if (new_str == NULL)
    {
        return NULL;
    }

    // 复制字符串
    for (size_t i = 0; i < len; i++)
    {
        new_str[i] = str[i];
    }

    return new_str;
}

/**
 * 拼接字符串（返回新字符串）
 */
char* my_strcat(const char* str1, const char* str2)
{
    if (str1 == NULL || str2 == NULL)
    {
        return NULL;
    }

    size_t len1 = strlen(str1);
    size_t len2 = strlen(str2);

    char* result = (char*)malloc(len1 + len2 + 1);
    if (result == NULL)
    {
        return NULL;
    }

    // 复制第一个字符串
    size_t i = 0;
    for (; i < len1; i++)
    {
        result[i] = str1[i];
    }

    // 复制第二个字符串
    for (size_t j = 0; j <= len2; j++)
    {
        result[i + j] = str2[j];
    }

    return result;
}

/**
 * 反转字符串（原地修改）
 */
void my_strrev(char* str)
{
    if (str == NULL)
    {
        return;
    }

    size_t len = strlen(str);

    // 双指针法
    for (size_t i = 0; i < len / 2; i++)
    {
        char temp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = temp;
    }
}

// ========== 练习 2：链表数据结构 ==========

typedef struct Node
{
    int data;
    struct Node* next;
} Node;

/**
 * 创建节点
 */
Node* Node_create(int data)
{
    Node* node = (Node*)malloc(sizeof(Node));
    if (node == NULL)
    {
        return NULL;
    }

    node->data = data;
    node->next = NULL;
    return node;
}

/**
 * 在头部插入
 */
void List_prepend(Node** head, int data)
{
    if (head == NULL)
    {
        return;
    }

    Node* new_node = Node_create(data);
    if (new_node == NULL)
    {
        return;
    }

    new_node->next = *head;
    *head = new_node;
}

/**
 * 在尾部插入
 */
void List_append(Node** head, int data)
{
    if (head == NULL)
    {
        return;
    }

    Node* new_node = Node_create(data);
    if (new_node == NULL)
    {
        return;
    }

    // 空链表
    if (*head == NULL)
    {
        *head = new_node;
        return;
    }

    // 找到最后一个节点
    Node* current = *head;
    while (current->next != NULL)
    {
        current = current->next;
    }

    current->next = new_node;
}

/**
 * 删除节点（按值）
 */
void List_remove(Node** head, int data)
{
    if (head == NULL || *head == NULL)
    {
        return;
    }

    // 删除头节点
    if ((*head)->data == data)
    {
        Node* temp = *head;
        *head = (*head)->next;
        free(temp);
        return;
    }

    // 删除其他节点
    Node* current = *head;
    while (current->next != NULL)
    {
        if (current->next->data == data)
        {
            Node* temp = current->next;
            current->next = current->next->next;
            free(temp);
            return;
        }
        current = current->next;
    }
}

/**
 * 反转链表
 */
void List_reverse(Node** head)
{
    if (head == NULL || *head == NULL)
    {
        return;
    }

    Node* prev = NULL;
    Node* current = *head;
    Node* next = NULL;

    while (current != NULL)
    {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    *head = prev;
}

/**
 * 打印链表
 */
void List_print(Node* head)
{
    printf("[");
    Node* current = head;
    while (current != NULL)
    {
        printf("%d", current->data);
        if (current->next != NULL)
        {
            printf(" -> ");
        }
        current = current->next;
    }
    printf("]\n");
}

/**
 * 销毁链表
 */
void List_destroy(Node** head)
{
    if (head == NULL)
    {
        return;
    }

    Node* current = *head;
    while (current != NULL)
    {
        Node* next = current->next;
        free(current);
        current = next;
    }

    *head = NULL;
}

// ========== 练习 3：动态矩阵 ==========

/**
 * 创建矩阵（连续内存分配）
 */
int** Matrix_create(int rows, int cols)
{
    // 分配指针数组
    int** matrix = (int**)malloc(rows * sizeof(int*));
    if (matrix == NULL)
    {
        return NULL;
    }

    // 分配连续数据块
    int* data = (int*)malloc(rows * cols * sizeof(int));
    if (data == NULL)
    {
        free(matrix);
        return NULL;
    }

    // 设置每行指针
    for (int i = 0; i < rows; i++)
    {
        matrix[i] = data + i * cols;
    }

    return matrix;
}

/**
 * 填充矩阵
 */
void Matrix_fill(int** matrix, int rows, int cols, int value)
{
    if (matrix == NULL)
    {
        return;
    }

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            matrix[i][j] = value;
        }
    }
}

/**
 * 矩阵加法
 */
int** Matrix_add(int** A, int** B, int rows, int cols)
{
    if (A == NULL || B == NULL)
    {
        return NULL;
    }

    int** C = Matrix_create(rows, cols);
    if (C == NULL)
    {
        return NULL;
    }

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            C[i][j] = A[i][j] + B[i][j];
        }
    }

    return C;
}

/**
 * 打印矩阵
 */
void Matrix_print(int** matrix, int rows, int cols)
{
    if (matrix == NULL)
    {
        return;
    }

    for (int i = 0; i < rows; i++)
    {
        printf("[ ");
        for (int j = 0; j < cols; j++)
        {
            printf("%3d ", matrix[i][j]);
        }
        printf("]\n");
    }
}

/**
 * 销毁矩阵（连续内存版本）
 */
void Matrix_destroy(int** matrix, int rows)
{
    if (matrix == NULL)
    {
        return;
    }

    // 释放数据块（第一行指向的内存）
    if (matrix[0] != NULL)
    {
        free(matrix[0]);
    }

    // 释放指针数组
    free(matrix);
}

// ========== 测试程序 ==========

void test_string_utils(void)
{
    printf("\n========== 测试字符串工具 ==========\n\n");

    // 测试 strdup
    char* str1 = my_strdup("Hello World");
    printf("my_strdup(\"Hello World\") = \"%s\"\n", str1);
    free(str1);

    // 测试 strcat
    char* str2 = my_strcat("Hello", " World");
    printf("my_strcat(\"Hello\", \" World\") = \"%s\"\n", str2);
    free(str2);

    // 测试 strrev
    char str3[] = "abcdef";
    printf("原字符串：%s\n", str3);
    my_strrev(str3);
    printf("反转后：%s\n", str3);
}

void test_linked_list(void)
{
    printf("\n========== 测试链表 ==========\n\n");

    Node* list = NULL;

    printf("添加元素：10, 20, 30\n");
    List_append(&list, 10);
    List_append(&list, 20);
    List_append(&list, 30);

    printf("链表内容：");
    List_print(list);

    printf("\n在头部插入 5\n");
    List_prepend(&list, 5);
    printf("链表内容：");
    List_print(list);

    printf("\n删除元素 20\n");
    List_remove(&list, 20);
    printf("链表内容：");
    List_print(list);

    printf("\n反转链表\n");
    List_reverse(&list);
    printf("链表内容：");
    List_print(list);

    List_destroy(&list);
    printf("\n链表已销毁\n");
}

void test_matrix(void)
{
    printf("\n========== 测试矩阵 ==========\n\n");

    int** A = Matrix_create(3, 3);
    int** B = Matrix_create(3, 3);

    Matrix_fill(A, 3, 3, 1);
    Matrix_fill(B, 3, 3, 2);

    printf("矩阵 A：\n");
    Matrix_print(A, 3, 3);

    printf("\n矩阵 B：\n");
    Matrix_print(B, 3, 3);

    int** C = Matrix_add(A, B, 3, 3);
    printf("\n矩阵 C = A + B：\n");
    Matrix_print(C, 3, 3);

    Matrix_destroy(A, 3);
    Matrix_destroy(B, 3);
    Matrix_destroy(C, 3);

    printf("\n矩阵已销毁\n");
}

int main()
{
    printf("╔════════════════════════════════════════════╗\n");
    printf("║          练习参考答案                      ║\n");
    printf("╚════════════════════════════════════════════╝\n");

    test_string_utils();
    test_linked_list();
    test_matrix();

    printf("\n╔════════════════════════════════════════════╗\n");
    printf("║           所有测试完成！                   ║\n");
    printf("╚════════════════════════════════════════════╝\n\n");

    return 0;
}
