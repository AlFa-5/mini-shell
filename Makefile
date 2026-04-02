CFLAGS = -Wall -g -Iinclude
SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)
OUT = mini-shell

all: $(OUT)

$(OUT) : $(OBJ)
	cc $(CFLAGS) -o $@ $^

clean:
	rm -f $(OBJ) $(OUT)

.PHONY: all clean