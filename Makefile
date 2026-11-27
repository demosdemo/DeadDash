CC = gcc
CFLAGS = -Wall -std=c11
LIBS = -lm -lX11 -lraylib
TARGET = g

SRCS = $(wildcard *.c)

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LIBS)

clean:
	rm -f $(TARGET)

.PHONY: all clean
