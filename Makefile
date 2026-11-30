CC = gcc
CFLAGS = -Ofast -Wall -std=c11 -flto
LIBS = -lm -lX11 -lraylib
TARGET = g

SRCS = $(wildcard *.c)

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LIBS)

clean:
	rm -f $(TARGET)

.PHONY: all clean
