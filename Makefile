CFLAGS ?= -O2 -g

CFLAGS += -std=gnu99

CFLAGS += -Wall -Werror -Wformat-security -Wignored-qualifiers -Winit-self \
	-Wswitch-default -Wpointer-arith -Wtype-limits -Wempty-body \
	-Wstrict-prototypes -Wold-style-declaration -Wold-style-definition \
	-Wmissing-parameter-type -Wmissing-field-initializers -Wnested-externs \
	-Wstack-usage=4096 -Wmissing-prototypes -Wfloat-equal -Wabsolute-value

CFLAGS += -fsanitize=undefined -fsanitize-undefined-trap-on-error

CC += -m32 -no-pie -fno-pie

LDLIBS = -lm

ASM = nasm
ASMFLAGS = -f elf32

.PHONY: all clean test

all: program

program: math_methods.o calc_func.o cli_parser.o tests.o main.o
	$(CC) $(CFLAGS) math_methods.o calc_func.o cli_parser.o tests.o main.o -o program

calc_func.o: calc_func.asm area.h
	$(ASM) $(ASMFLAGS) calc_func.asm -o calc_func.o

math_methods.o: math_methods.c area.h
	$(CC) $(CFLAGS) -c math_methods.c -o math_methods.o

cli_parser.o: cli_parser.c area.h
	$(CC) $(CFLAGS) -c cli_parser.c -o cli_parser.o

tests.o: tests.c area.h
	$(CC) $(CFLAGS) -c tests.c -o tests.o

main.o: main.c area.h
	$(CC) $(CFLAGS) -c main.c -o main.o

test: program
	@echo "--- Tests for root ---"
	./program --test-root 1:2:2:4:0.0001:3.56155
	./program --test-root 1:3:-2.0:0.0:0.001:-0.8933
	./program --test-root 2:3:2.0:3.5:0.00001:2.3881541
	@echo "--- Tests for integral ---"
	./program --test-integral 1:2:4:0.001:2.0
	./program --test-integral 2:1.0:8.0:0.00001:15.317766
	./program --test-integral 3:0.0:2.5:0.0001:1.01563

clean:
	rm -f *.o program
