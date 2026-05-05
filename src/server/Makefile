CC = gcc
CFLAGS = -Wall -pthread
OBJS = network.o bank.o main.o
TARGET = server_multithread

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean