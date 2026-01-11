/*
 * exercise3_observer.c - 练习：观察者模式
 *
 * 任务：实现一个简单的观察者模式（发布-订阅系统）
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_OBSERVERS 10

// TODO: 定义 Observer 类型
// typedef void (*Observer)(void* data);

// TODO: 定义观察者列表
// Observer observers[MAX_OBSERVERS];
// int observer_count = 0;

// ===== Subject（主题）函数 =====

// TODO: 实现 subject_attach 函数
void subject_attach(/* Observer observer */)
{
    // 检查观察者列表是否已满
    // 检查观察者是否已存在
    // 添加观察者到列表
    // printf("已注册观察者 #%d\n", observer_count);
}

// TODO: 实现 subject_detach 函数
void subject_detach(/* Observer observer */)
{
    // 在列表中查找观察者
    // 移除观察者（通过移动后续元素）
    // printf("已注销观察者\n");
}

// TODO: 实现 subject_notify 函数
void subject_notify(void *data)
{
    // 遍历所有观察者
    // 调用每个观察者
    // printf("通知 %d 个观察者\n", observer_count);
}

// ===== 观察者实现示例 =====

// 温度数据结构
typedef struct
{
    float temperature;
    char unit; // 'C' 或 'F'
} TemperatureData;

// 观察者 1：显示观察者
void display_observer(void *data)
{
    TemperatureData *temp = (TemperatureData *)data;
    printf("  [显示] 当前温度: %.1f°%c\n", temp->temperature, temp->unit);
}

// 观察者 2：警报观察者
void alarm_observer(void *data)
{
    TemperatureData *temp = (TemperatureData *)data;
    // TODO: 实现温度警报逻辑
    // 如果温度超过 30°C，发出警报
    /*
    if (temp->unit == 'C' && temp->temperature > 30.0f) {
        printf("  [警报] ⚠️  温度过高！\n");
    } else if (temp->unit == 'C' && temp->temperature < 10.0f) {
        printf("  [警报] ⚠️  温度过低！\n");
    }
    */
}

// 观察者 3：日志观察者
void logger_observer(void *data)
{
    TemperatureData *temp = (TemperatureData *)data;
    // TODO: 实现日志记录
    // printf("  [日志] 记录温度: %.1f°%c\n", temp->temperature, temp->unit);
}

// 观察者 4：统计观察者
void statistics_observer(void *data)
{
    static int count = 0;
    static float sum = 0.0f;

    TemperatureData *temp = (TemperatureData *)data;

    // TODO: 实现统计逻辑
    // 计算平均温度
    /*
    count++;
    sum += temp->temperature;
    float avg = sum / count;
    printf("  [统计] 平均温度: %.1f°%c (样本数: %d)\n",
           avg, temp->unit, count);
    */
}

// ===== 辅助函数 =====
void update_temperature(float temp, char unit)
{
    printf("\n温度更新: %.1f°%c\n", temp, unit);
    TemperatureData data = {.temperature = temp, .unit = unit};
    subject_notify(&data);
}

int main()
{
    printf("========== 观察者模式练习 ==========\n");
    printf("模拟温度监控系统\n");

    // TODO: 注册观察者
    /*
    subject_attach(display_observer);
    subject_attach(alarm_observer);
    subject_attach(logger_observer);
    subject_attach(statistics_observer);
    */

    // TODO: 模拟温度变化
    /*
    update_temperature(25.0f, 'C');
    update_temperature(32.0f, 'C');
    update_temperature(8.0f, 'C');
    update_temperature(22.0f, 'C');
    */

    // TODO: 注销一个观察者
    /*
    printf("\n========== 注销日志观察者 ==========\n");
    subject_detach(logger_observer);

    update_temperature(28.0f, 'C');
    */

    printf("\n========== 练习完成 ==========\n");
    return 0;
}
