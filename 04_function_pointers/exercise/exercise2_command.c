/*
 * exercise2_command.c - 练习：命令模式
 *
 * 任务：实现一个简单的命令系统，支持命令执行和撤销
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HISTORY 10

// TODO: 定义 Command 结构体
typedef struct
{
    void (*execute)(void *data);
    void (*undo)(void *data);
    void *data;
    char description[50];
} Command;

// 命令历史
// TODO: 定义全局变量存储命令历史
// Command* command_history[MAX_HISTORY];
// int history_count = 0;

// 全局数据（用于演示）
int global_value = 0;

// ===== 命令数据结构 =====
typedef struct
{
    int amount;
} AddCommandData;

typedef struct
{
    int amount;
} SubtractCommandData;

// ===== 添加命令 =====
void add_execute(void *data)
{
    AddCommandData *cmd_data = (AddCommandData *)data;
    printf("  执行: 添加 %d\n", cmd_data->amount);
    // TODO: 实现添加操作
    // global_value += cmd_data->amount;
}

void add_undo(void *data)
{
    AddCommandData *cmd_data = (AddCommandData *)data;
    printf("  撤销: 减去 %d\n", cmd_data->amount);
    // TODO: 实现撤销操作
    // global_value -= cmd_data->amount;
}

// ===== 减法命令 =====
void subtract_execute(void *data)
{
    SubtractCommandData *cmd_data = (SubtractCommandData *)data;
    printf("  执行: 减去 %d\n", cmd_data->amount);
    // TODO: 实现减法操作
}

void subtract_undo(void *data)
{
    SubtractCommandData *cmd_data = (SubtractCommandData *)data;
    printf("  撤销: 添加 %d\n", cmd_data->amount);
    // TODO: 实现撤销操作
}

// ===== 命令管理函数 =====

// TODO: 实现 execute_command 函数
void execute_command(Command *cmd)
{
    // 执行命令
    // 将命令添加到历史记录
    // printf("执行命令: %s\n", cmd->description);
}

// TODO: 实现 undo_last_command 函数
void undo_last_command()
{
    // 检查历史记录是否为空
    // 撤销最后一个命令
    // 从历史记录中移除
    // printf("撤销命令\n");
}

// TODO: 实现 create_add_command 函数
Command *create_add_command(int amount)
{
    // 分配内存
    // 初始化命令
    // 返回命令指针
    return NULL; // 替换为实际实现
}

// TODO: 实现 create_subtract_command 函数
Command *create_subtract_command(int amount)
{
    // 分配内存
    // 初始化命令
    // 返回命令指针
    return NULL; // 替换为实际实现
}

// 清理命令
void destroy_command(Command *cmd)
{
    if (cmd != NULL)
    {
        if (cmd->data != NULL)
        {
            free(cmd->data);
        }
        free(cmd);
    }
}

int main()
{
    printf("========== 命令模式练习 ==========\n\n");

    printf("初始值: %d\n\n", global_value);

    // TODO: 创建和执行命令
    /*
    Command* cmd1 = create_add_command(10);
    execute_command(cmd1);
    printf("当前值: %d\n\n", global_value);

    Command* cmd2 = create_add_command(5);
    execute_command(cmd2);
    printf("当前值: %d\n\n", global_value);

    Command* cmd3 = create_subtract_command(3);
    execute_command(cmd3);
    printf("当前值: %d\n\n", global_value);

    // 撤销操作
    printf("开始撤销操作：\n");
    undo_last_command();
    printf("当前值: %d\n\n", global_value);

    undo_last_command();
    printf("当前值: %d\n\n", global_value);

    undo_last_command();
    printf("当前值: %d\n\n", global_value);

    // 尝试撤销空历史
    undo_last_command();
    */

    printf("\n========== 练习完成 ==========\n");
    return 0;
}
