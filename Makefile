# 專案名稱
TARGET = state_machine_app

# 編譯器與選項
CC = gcc
CFLAGS = -Wall -Wextra -std=c11

# 原始碼與標頭檔
SRCS = main.c state_machine.c
OBJS = $(SRCS:.c=.o)
HEADERS = state_machine.h states.h

# 編譯規則
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# 清理
clean:
	del /Q $(OBJS) $(TARGET)
# 	rm -f $(OBJS) $(TARGET)
