CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -g -Wno-unused-result

TARGET  = minish
SRCS    = main.c lexer.c parser.c executor.c builtins.c history.c
OBJS    = $(SRCS:.c=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

# Dependency headers (so a header change triggers a rebuild)
main.o:     main.c     lexer.h parser.h executor.h history.h builtins.h
lexer.o:    lexer.c    lexer.h
parser.o:   parser.c   parser.h lexer.h
executor.o: executor.c executor.h parser.h builtins.h
builtins.o: builtins.c builtins.h parser.h history.h
history.o:  history.c  history.h

run: all
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
