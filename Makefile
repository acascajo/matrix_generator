CC := mpicc

sources := matrix_gen.c 

binaries := matrix_gen

objects := $(sources:.c=.o)
depends := $(sources:.c=.d)

CFLAGS := -std=gnu99 -Wall -Wextra -Werror=uninitialized -O2 -g
.PHONY: all clean

all: $(binaries)

clean:
	$(RM) $(binaries)
	$(RM) $(objects)
	$(RM) $(depends)


$(objects): %.o: %.c

matrix_gen: CFLAGS +=
matrix_gen: LDLIBS += 

-include $(depends)
