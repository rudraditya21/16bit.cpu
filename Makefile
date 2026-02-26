CC := clang
CFLAGS := -Wall -Wextra -std=c11 -I.
TARGET := 16bit-cpu

SRCS := main.c $(wildcard src/*.c)
OBJS := $(SRCS:.c=.o)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
