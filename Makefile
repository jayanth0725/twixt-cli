CC      = gcc

CFLAGS  = -Wall -Wextra -g -O0

TARGET  = twixt

SRC     = main3.c board.c connections.c

OBJ     = $(SRC:.c=.o)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -f $(TARGET) $(OBJ)