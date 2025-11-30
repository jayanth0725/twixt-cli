CC      = gcc

CFLAGS  = -Wall -Wextra -g -O0

TARGET  = twixt

SRC     = main.c board.c connections.c wincheck.c

OBJ     = $(SRC:.c=.o)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -f $(TARGET) $(OBJ)