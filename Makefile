CC = gcc
CFLAGS = -std=c11 -Wall -Werror -g
LDLIBS = -lm
OUTPUT = ps2

COLOUR_YELLOW = "\033[1;33m"
COLOUR_RED = "\033[0;31m"
COLOUR_PURPLE = "\033[1;35m"
COLOUR_RESET = "\033[0m"

CPPCHECK = cppcheck --enable=performance --error-exitcode=1 --quiet

SRC = $(wildcard *.c)
OBJ = $(SRC:.c=.o)

all: $(OUTPUT)

$(OUTPUT): $(OBJ)
	@echo $(COLOUR_PURPLE)Building finish$(COLOUR_RESET)  
	@$(CC) $(CFLAGS) $^ $(LDLIBS) -o $(OUTPUT)  

%.o: %.c
	@echo $(COLOUR_YELLOW)Building $@ $(COLOUR_RESET)  
	@$(CC) $(CFLAGS) -c $^ -o $@  
	@$(CPPCHECK) $^  

clean:
	@echo $(COLOUR_RED)Cleanup $(COLOUR_RESET)  
	@rm -f $(OBJ) $(OUTPUT)
	