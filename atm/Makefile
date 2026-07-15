# ATM Simulation System
# Compiler: MinGW GCC (Windows)

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11
TARGET  = atm.exe
SRCDIR  = src
SRCS    = $(SRCDIR)/main.c \
          $(SRCDIR)/utils.c \
          $(SRCDIR)/file_io.c \
          $(SRCDIR)/auth.c \
          $(SRCDIR)/account.c \
          $(SRCDIR)/admin.c

all:
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	del $(TARGET) accounts.dat
