CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2
OBJS = main.o game.o bitops.o
TARGET = checkers

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
