CC      = gcc

CFLAGS  = -Wall -Wextra -g -O0 -MMD -MP

TARGET  = twixt

SRC     = main.c board.c connections.c wincheck.c

OBJ     = $(SRC:.c=.o)
DEP     = $(OBJ:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

-include $(DEP)

.PHONY: all clean
clean:
	rm -f $(OBJ) $(DEP) $(TARGET)
