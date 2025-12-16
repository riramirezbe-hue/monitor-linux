CC = gcc
CFLAGS = -Wall -Isrc
LDFLAGS = -lncurses

SRCS = src/main.c src/parser.c src/ui.c
OBJS = $(SRCS:.c=.o)
TARGET = monitor

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)