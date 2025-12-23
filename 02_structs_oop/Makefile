# Makefile for Person OOP example

CC = gcc
CFLAGS = -Wall -Wextra -g -std=c11
TARGET = person_demo

# 源文件和对象文件
SRCS = main.c person.c
OBJS = $(SRCS:.c=.o)

# 默认目标
all: $(TARGET)

# 链接
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)
	@echo "✅ 编译完成！运行: ./$(TARGET)"

# 编译
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# 清理
clean:
	rm -f $(OBJS) $(TARGET)
	@echo "🧹 清理完成"

# 运行
run: $(TARGET)
	./$(TARGET)

# 检查内存泄漏（如果有 valgrind）
memcheck: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET)

.PHONY: all clean run memcheck
