# Makefile for exercise

CC = gcc
CFLAGS = -Wall -Wextra -g
TARGET = person_demo
SOURCES = main.c person.c
OBJECTS = $(SOURCES:.c=.o)

# 默认目标
all: $(TARGET)

# 链接
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^
	@echo "✅ 编译成功！运行: ./$(TARGET)"

# 编译
%.o: %.c person.h
	$(CC) $(CFLAGS) -c $<

# 清理
clean:
	rm -f $(OBJECTS) $(TARGET)
	@echo "🧹 清理完成"

# 运行
run: $(TARGET)
	./$(TARGET)

# 检查内存泄漏（macOS）
check: $(TARGET)
	@echo "🔍 检查内存泄漏..."
	leaks --atExit -- ./$(TARGET)

.PHONY: all clean run check
