# Makefile for 04_function_pointers exercises

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2

# 练习目标
EXERCISES = exercise1 exercise2 exercise3

# 所有目标
all: $(EXERCISES)

# 练习 1：Map 函数
exercise1: exercise1_map.c
	$(CC) $(CFLAGS) -o exercise1 exercise1_map.c

# 练习 2：命令模式
exercise2: exercise2_command.c
	$(CC) $(CFLAGS) -o exercise2 exercise2_command.c

# 练习 3：观察者模式
exercise3: exercise3_observer.c
	$(CC) $(CFLAGS) -o exercise3 exercise3_observer.c

# 清理
clean:
	rm -f $(EXERCISES) *.o

# 声明伪目标
.PHONY: all clean
