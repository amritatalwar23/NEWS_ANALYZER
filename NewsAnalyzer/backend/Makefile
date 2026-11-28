# ============================================================
# Makefile for News Redundancy & Information Overload Analyzer
# ============================================================
#
# WHAT IS A MAKEFILE?
# A Makefile is a special file that automates compilation.
# Instead of typing the full gcc command every time, you just
# type "make" and it handles everything.
#
# HOW TO USE:
#   make          → compile the program
#   make clean    → delete compiled files (start fresh)
#   make run      → compile AND run the program
#
# NOTE: On Windows with MinGW, use:
#   C:\MinGW\bin\mingw32-make.exe
# or add C:\MinGW\bin to your PATH and just use: make
# ============================================================

# The C compiler we want to use
CC = C:\MinGW\bin\gcc.exe

# Compiler flags:
#   -Wall   → show ALL warnings (never ignore warnings!)
#   -Wextra → show EXTRA warnings
#   -g      → include debug information (useful for finding bugs)
#   -std=c99 → use C99 standard (allows // comments, declares in loops, etc.)
CFLAGS = -Wall -Wextra -g -std=c99

# The name of our final executable program
TARGET = news_analyzer.exe

# List all our .c source files here (we'll add more as we build)
SRCS = main.c

# Object files are intermediate compiled files (.o)
# The pattern %.o: %.c means "for each .c file, make a .o file"
OBJS = $(SRCS:.c=.o)

# ---- DEFAULT RULE: "make" or "make all" ----
# This compiles everything and creates news_analyzer.exe
all: $(TARGET)
	@echo.
	@echo [SUCCESS] Compiled: $(TARGET)
	@echo [INFO]    Run with: $(TARGET)

# ---- LINK RULE ----
# This takes all .o files and links them into the final .exe
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# ---- COMPILE RULE ----
# This compiles each .c file into a .o file
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# ---- CLEAN RULE: "make clean" ----
# Deletes compiled files so we can start fresh
clean:
	del /Q *.o *.exe 2>NUL || echo Nothing to clean

# ---- RUN RULE: "make run" ----
# Compiles and immediately runs the program
run: $(TARGET)
	.\$(TARGET)

# Tell Make these are not real files (they're just command names)
.PHONY: all clean run
