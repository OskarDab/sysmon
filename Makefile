CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Werror -pedantic
TARGET  := sysmon
SRCS    := src/main.c
OBJS    := $(SRCS:.c=.o)

.PHONY: all debug clean

all: CFLAGS += -O2
all: $(TARGET)

debug: CFLAGS += -g -O0
debug: clean $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	rm -f $(TARGET) $(OBJS)
