# 
# Makefile of project Chip 8
# 
# Written by Gustavo Bacagine <gustavo.bacagine@protonmail.com> in Jul 2025
# 

TARGET = chip8
SRCDIR = src
INCDIR = include
OBJDIR = obj
BINDIR = bin
SRC = $(wildcard $(SRCDIR)/*.c)
OBJS = $(patsubst $(SRCDIR)/%,$(OBJDIR)/%,$(SRC:.c=.o))
BIN = $(BINDIR)/$(TARGET)
LDFLAGS = 
LDLIBS = -lm -lSDL2
CFLAGS = -I $(INCDIR) -std=c89 -pedantic -Wall -Wextra -Werror -Wstrict-prototypes -Wmissing-prototypes -Wconversion -Wshadow -Wundef -Wpointer-arith -Wcast-align -Wwrite-strings -Waggregate-return -Wswitch-default -Wswitch-enum -Wuninitialized -Wfloat-equal -Wbad-function-cast -Wstrict-overflow=5 -march=x86-64 -mtune=generic -pipe
CC = gcc

ifdef CHIP48
	CFLAGS += -DCHIP48
endif

ifdef LINUX
	CFLAGS += -DLINUX
endif

ifdef DEBUG
	CFLAGS += -DDEBUG -g -ggdb -O0
else
	CFLAGS += -O2
endif

all: $(OBJDIR) $(BINDIR) $(BIN)

$(OBJDIR):
	mkdir $@
$(BINDIR):
	mkdir $@

$(BIN): $(OBJS)
	$(CC) -o $@ $^ $(CFLAGS) $(LDLIBS) 

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	$(CC) $(CFLAGS) -c $^ -o $@

doc:
	mkdir -p doc && doxygen Doxyfile

man:
	mkdir -p man && help2man $(BIN) > man/chip8.1 && gzip man/chip8.1

clean:
	rm -rf obj

distclean: clean
	rm -rf bin
	rm -rf *.log

.PHONY: all doc man clean distclean

