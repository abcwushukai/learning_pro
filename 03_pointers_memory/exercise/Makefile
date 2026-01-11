# Makefile for exercises

CC = gcc
CFLAGS = -Wall -Wextra -g -std=c11
TARGET = exercise_test

.PHONY: all clean test

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) -o $@ $^

test: $(TARGET)
	@echo "运行测试..."
	./$(TARGET)
	@echo ""
	@echo "使用 Valgrind 检测内存泄漏..."
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET)

clean:
	rm -f $(TARGET) *.o
