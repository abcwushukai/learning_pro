# Makefile for 04_function_pointers

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
LDFLAGS = -lm

# 目标可执行文件
TARGETS = func_ptr_demo callback_demo polymorphism_demo

# 所有目标
all: $(TARGETS)

# 基础函数指针演示
func_ptr_demo: main.c
	$(CC) $(CFLAGS) -o func_ptr_demo main.c

# 回调函数演示
callback_demo: callback_demo.c
	$(CC) $(CFLAGS) -o callback_demo callback_demo.c

# 多态演示
polymorphism_demo: polymorphism_demo.c
	$(CC) $(CFLAGS) $(LDFLAGS) -o polymorphism_demo polymorphism_demo.c

# 运行所有演示
run: all
	@echo "========== 运行基础函数指针演示 =========="
	@./func_ptr_demo
	@echo ""
	@echo "========== 运行回调函数演示 =========="
	@./callback_demo
	@echo ""
	@echo "========== 运行多态演示 =========="
	@./polymorphism_demo

# 清理
clean:
	rm -f $(TARGETS) *.o

# 声明伪目标
.PHONY: all run clean
