CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -g

TARGET  = test_hash_table
SRCS    = hash_table.c test_hash_table.c
OBJS    = $(SRCS:.c=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

run: all
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
