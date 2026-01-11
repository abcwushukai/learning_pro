# Makefile for 03_pointers_memory

CC = gcc
CFLAGS = -Wall -Wextra -g -std=c11
TARGETS = pointer_demo advanced_demo

.PHONY: all clean

all: $(TARGETS)

# 基础指针演示
pointer_demo: main.o
	$(CC) $(CFLAGS) -o $@ $^

main.o: main.c
	$(CC) $(CFLAGS) -c $<

# 高级内存管理演示
advanced_demo: advanced_demo.o memory_utils.o
	$(CC) $(CFLAGS) -o $@ $^

advanced_demo.o: advanced_demo.c memory_utils.h
	$(CC) $(CFLAGS) -c $<

memory_utils.o: memory_utils.c memory_utils.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o $(TARGETS)

# 运行所有演示
run: all
	@echo "========== 运行基础指针演示 =========="
	./pointer_demo
	@echo ""
	@echo "========== 运行高级内存管理演示 =========="
	./advanced_demo
