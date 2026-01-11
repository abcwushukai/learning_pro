/*
 * polymorphism_demo.c - 多态演示
 *
 * 使用函数指针模拟面向对象的多态性
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// ===== 1. 图形系统：经典多态示例 =====

// 虚函数表（VTable）
typedef struct ShapeVTable
{
    void (*draw)(void *self);
    float (*area)(void *self);
    float (*perimeter)(void *self);
    const char *(*get_type)(void *self);
    void (*destroy)(void *self);
} ShapeVTable;

// 基类：Shape
typedef struct Shape
{
    ShapeVTable *vtable;
    int x, y; // 位置
} Shape;

// ===== Circle 类 =====
typedef struct Circle
{
    Shape base; // 继承
    float radius;
} Circle;

void Circle_draw(void *self)
{
    Circle *c = (Circle *)self;
    printf("  绘制圆形: 中心(%d, %d), 半径=%.2f\n",
           c->base.x, c->base.y, c->radius);
}

float Circle_area(void *self)
{
    Circle *c = (Circle *)self;
    return 3.14159f * c->radius * c->radius;
}

float Circle_perimeter(void *self)
{
    Circle *c = (Circle *)self;
    return 2.0f * 3.14159f * c->radius;
}

const char *Circle_get_type(void *self)
{
    return "Circle";
}

void Circle_destroy(void *self)
{
    free(self);
}

// Circle 的虚函数表
ShapeVTable CircleVTable = {
    .draw = Circle_draw,
    .area = Circle_area,
    .perimeter = Circle_perimeter,
    .get_type = Circle_get_type,
    .destroy = Circle_destroy};

Circle *Circle_create(int x, int y, float radius)
{
    Circle *c = (Circle *)malloc(sizeof(Circle));
    if (c == NULL)
        return NULL;

    c->base.vtable = &CircleVTable;
    c->base.x = x;
    c->base.y = y;
    c->radius = radius;
    return c;
}

// ===== Rectangle 类 =====
typedef struct Rectangle
{
    Shape base;
    float width, height;
} Rectangle;

void Rectangle_draw(void *self)
{
    Rectangle *r = (Rectangle *)self;
    printf("  绘制矩形: 左上角(%d, %d), 宽=%.2f, 高=%.2f\n",
           r->base.x, r->base.y, r->width, r->height);
}

float Rectangle_area(void *self)
{
    Rectangle *r = (Rectangle *)self;
    return r->width * r->height;
}

float Rectangle_perimeter(void *self)
{
    Rectangle *r = (Rectangle *)self;
    return 2.0f * (r->width + r->height);
}

const char *Rectangle_get_type(void *self)
{
    return "Rectangle";
}

void Rectangle_destroy(void *self)
{
    free(self);
}

ShapeVTable RectangleVTable = {
    .draw = Rectangle_draw,
    .area = Rectangle_area,
    .perimeter = Rectangle_perimeter,
    .get_type = Rectangle_get_type,
    .destroy = Rectangle_destroy};

Rectangle *Rectangle_create(int x, int y, float width, float height)
{
    Rectangle *r = (Rectangle *)malloc(sizeof(Rectangle));
    if (r == NULL)
        return NULL;

    r->base.vtable = &RectangleVTable;
    r->base.x = x;
    r->base.y = y;
    r->width = width;
    r->height = height;
    return r;
}

// ===== Triangle 类 =====
typedef struct Triangle
{
    Shape base;
    float side1, side2, side3;
} Triangle;

void Triangle_draw(void *self)
{
    Triangle *t = (Triangle *)self;
    printf("  绘制三角形: 位置(%d, %d), 边长=(%.2f, %.2f, %.2f)\n",
           t->base.x, t->base.y, t->side1, t->side2, t->side3);
}

float Triangle_area(void *self)
{
    Triangle *t = (Triangle *)self;
    // 使用海伦公式
    float s = (t->side1 + t->side2 + t->side3) / 2.0f;
    return sqrtf(s * (s - t->side1) * (s - t->side2) * (s - t->side3));
}

float Triangle_perimeter(void *self)
{
    Triangle *t = (Triangle *)self;
    return t->side1 + t->side2 + t->side3;
}

const char *Triangle_get_type(void *self)
{
    return "Triangle";
}

void Triangle_destroy(void *self)
{
    free(self);
}

ShapeVTable TriangleVTable = {
    .draw = Triangle_draw,
    .area = Triangle_area,
    .perimeter = Triangle_perimeter,
    .get_type = Triangle_get_type,
    .destroy = Triangle_destroy};

Triangle *Triangle_create(int x, int y, float s1, float s2, float s3)
{
    Triangle *t = (Triangle *)malloc(sizeof(Triangle));
    if (t == NULL)
        return NULL;

    t->base.vtable = &TriangleVTable;
    t->base.x = x;
    t->base.y = y;
    t->side1 = s1;
    t->side2 = s2;
    t->side3 = s3;
    return t;
}

// ===== 多态函数（通过基类指针调用） =====
void Shape_draw(Shape *shape)
{
    shape->vtable->draw(shape);
}

float Shape_area(Shape *shape)
{
    return shape->vtable->area(shape);
}

float Shape_perimeter(Shape *shape)
{
    return shape->vtable->perimeter(shape);
}

const char *Shape_get_type(Shape *shape)
{
    return shape->vtable->get_type(shape);
}

void Shape_destroy(Shape *shape)
{
    shape->vtable->destroy(shape);
}

void demo_polymorphism()
{
    printf("\n========== 多态演示 ==========\n");

    // 创建不同类型的图形
    Shape *shapes[5];
    shapes[0] = (Shape *)Circle_create(10, 10, 5.0f);
    shapes[1] = (Shape *)Rectangle_create(20, 20, 8.0f, 6.0f);
    shapes[2] = (Shape *)Triangle_create(30, 30, 3.0f, 4.0f, 5.0f);
    shapes[3] = (Shape *)Circle_create(40, 40, 7.5f);
    shapes[4] = (Shape *)Rectangle_create(50, 50, 10.0f, 10.0f);

    printf("\n所有图形信息：\n");
    for (int i = 0; i < 5; i++)
    {
        printf("\n图形 %d (%s):\n", i + 1, Shape_get_type(shapes[i]));
        Shape_draw(shapes[i]);
        printf("  面积: %.2f\n", Shape_area(shapes[i]));
        printf("  周长: %.2f\n", Shape_perimeter(shapes[i]));
    }

    // 计算总面积
    float total_area = 0.0f;
    for (int i = 0; i < 5; i++)
    {
        total_area += Shape_area(shapes[i]);
    }
    printf("\n所有图形总面积: %.2f\n", total_area);

    // 清理资源
    printf("\n清理资源...\n");
    for (int i = 0; i < 5; i++)
    {
        Shape_destroy(shapes[i]);
    }
}

// ===== 2. 策略模式示例 =====

// 排序策略接口
typedef struct SortStrategy
{
    void (*sort)(int *arr, int size);
    const char *name;
} SortStrategy;

// 冒泡排序 ：时间复杂度 O(n^2) 空间复杂度 O(1)
void bubble_sort(int *arr, int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// 选择排序：时间复杂度 O(n^2) 空间复杂度 O(1)
void selection_sort(int *arr, int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        int min_idx = i;
        for (int j = i + 1; j < size; j++)
        {
            if (arr[j] < arr[min_idx])
            {
                min_idx = j;
            }
        }
        if (min_idx != i)
        {
            int temp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = temp;
        }
    }
}

// 插入排序
void insertion_sort(int *arr, int size)
{
    for (int i = 1; i < size; i++)
    {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// 策略上下文
typedef struct Sorter
{
    SortStrategy *strategy;
} Sorter;

void Sorter_set_strategy(Sorter *sorter, SortStrategy *strategy)
{
    sorter->strategy = strategy;
}

void Sorter_execute(Sorter *sorter, int *arr, int size)
{
    printf("使用 %s 排序...\n", sorter->strategy->name);
    sorter->strategy->sort(arr, size);
}

void demo_strategy_pattern()
{
    printf("\n========== 策略模式演示 ==========\n");

    // 定义策略
    SortStrategy bubble = {.sort = bubble_sort, .name = "冒泡排序"};
    SortStrategy selection = {.sort = selection_sort, .name = "选择排序"};
    SortStrategy insertion = {.sort = insertion_sort, .name = "插入排序"};

    int arr1[] = {64, 34, 25, 12, 22, 11, 90};
    int arr2[] = {64, 34, 25, 12, 22, 11, 90};
    int arr3[] = {64, 34, 25, 12, 22, 11, 90};
    int size = 7;

    Sorter sorter;

    // 使用冒泡排序
    Sorter_set_strategy(&sorter, &bubble);
    Sorter_execute(&sorter, arr1, size);
    printf("结果: ");
    for (int i = 0; i < size; i++)
        printf("%d ", arr1[i]);
    printf("\n\n");

    // 切换到选择排序
    Sorter_set_strategy(&sorter, &selection);
    Sorter_execute(&sorter, arr2, size);
    printf("结果: ");
    for (int i = 0; i < size; i++)
        printf("%d ", arr2[i]);
    printf("\n\n");

    // 切换到插入排序
    Sorter_set_strategy(&sorter, &insertion);
    Sorter_execute(&sorter, arr3, size);
    printf("结果: ");
    for (int i = 0; i < size; i++)
        printf("%d ", arr3[i]);
    printf("\n");
}

// ===== 3. 状态模式示例 =====

typedef enum
{
    STATE_IDLE,
    STATE_RUNNING,
    STATE_PAUSED,
    STATE_STOPPED
} StateType;

typedef struct StateMachine StateMachine; // 状态机结构体

typedef struct State
{
    StateType type;
    void (*on_enter)(StateMachine *sm);
    void (*on_update)(StateMachine *sm);
    void (*on_exit)(StateMachine *sm);
    const char *name;
} State;

struct StateMachine
{
    State *current_state; // 当前状态
    int counter;          // 计数器
};

// Idle 状态
void Idle_on_enter(StateMachine *sm) // 状态进入时调用
{
    printf("  进入空闲状态\n");
}
void Idle_on_update(StateMachine *sm) {}
void Idle_on_exit(StateMachine *sm) // 状态离开时调用
{
    printf("  离开空闲状态\n");
}

// Running 状态
void Running_on_enter(StateMachine *sm)
{
    printf("  进入运行状态\n");
    sm->counter = 0;
}
void Running_on_update(StateMachine *sm)
{
    sm->counter++;
    printf("  运行中... 计数: %d\n", sm->counter);
}
void Running_on_exit(StateMachine *sm)
{
    printf("  离开运行状态\n");
}

// Paused 状态
void Paused_on_enter(StateMachine *sm)
{
    printf("  进入暂停状态 (计数暂停在: %d)\n", sm->counter);
}
void Paused_on_update(StateMachine *sm) {}
void Paused_on_exit(StateMachine *sm)
{
    printf("  离开暂停状态\n");
}

// Stopped 状态
void Stopped_on_enter(StateMachine *sm)
{
    printf("  进入停止状态 (最终计数: %d)\n", sm->counter);
}
void Stopped_on_update(StateMachine *sm) {}
void Stopped_on_exit(StateMachine *sm)
{
    printf("  离开停止状态\n");
}

// 状态定义
State IdleState = {
    .type = STATE_IDLE,
    .on_enter = Idle_on_enter,
    .on_update = Idle_on_update,
    .on_exit = Idle_on_exit,
    .name = "Idle"};

State RunningState = {
    .type = STATE_RUNNING,
    .on_enter = Running_on_enter,
    .on_update = Running_on_update,
    .on_exit = Running_on_exit,
    .name = "Running"};

State PausedState = {
    .type = STATE_PAUSED,
    .on_enter = Paused_on_enter,
    .on_update = Paused_on_update,
    .on_exit = Paused_on_exit,
    .name = "Paused"};

State StoppedState = {
    .type = STATE_STOPPED,
    .on_enter = Stopped_on_enter,
    .on_update = Stopped_on_update,
    .on_exit = Stopped_on_exit,
    .name = "Stopped"};

void StateMachine_change_state(StateMachine *sm, State *new_state)
{
    if (sm->current_state != NULL)
    {
        sm->current_state->on_exit(sm);
    }
    sm->current_state = new_state;
    sm->current_state->on_enter(sm);
}

void StateMachine_update(StateMachine *sm)
{
    if (sm->current_state != NULL)
    {
        sm->current_state->on_update(sm);
    }
}

void demo_state_pattern()
{
    printf("\n========== 状态模式演示 ==========\n");

    StateMachine sm = {.current_state = NULL, .counter = 0};

    printf("\n1. 切换到 Idle:\n");
    StateMachine_change_state(&sm, &IdleState);

    printf("\n2. 切换到 Running:\n");
    StateMachine_change_state(&sm, &RunningState);
    for (int i = 0; i < 3; i++)
    {
        StateMachine_update(&sm);
    }

    printf("\n3. 切换到 Paused:\n");
    StateMachine_change_state(&sm, &PausedState);

    printf("\n4. 切换回 Running:\n");
    StateMachine_change_state(&sm, &RunningState);
    for (int i = 0; i < 2; i++)
    {
        StateMachine_update(&sm);
    }

    printf("\n5. 切换到 Stopped:\n");
    StateMachine_change_state(&sm, &StoppedState);
}

// ===== 主函数 =====
int main()
{
    printf("========== C 语言多态与设计模式演示 ==========\n");

    // 1. 多态
    demo_polymorphism();

    // 2. 策略模式
    demo_strategy_pattern();

    // 3. 状态模式
    demo_state_pattern();

    printf("\n========== 程序结束 ==========\n");
    return 0;
}