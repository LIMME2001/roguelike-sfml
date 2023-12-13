#
# Makefile
# Base is taken from: https://gitlab.liu.se/tddi82-material/spelskelett
# 

# Folders
SRC = src

# this is the directory I will compile from (i.e. the argument to -I)
IDIR := include

# all object files will be put here
OBJDIR := objdir

# Compiler (g++)
CCC = g++

# Compiling flags
CCFLAGS=-std=c++17 -Wall -Wextra -Wno-unused-parameter
LDFLAGS=-lsfml-window -lsfml-graphics -lsfml-system -lsfml-audio

# Object modules
OBJECTS := $(patsubst $(SRC)/%.cc,$(OBJDIR)/%.o,$(wildcard $(SRC)/*))

.PHONY: play clean zap

# Link the objectfiles to create game.
play: $(OBJECTS) 
	$(CCC) -I$(IDIR) $(CCFLAGS) -o play $(OBJECTS) $(LDFLAGS)

# Create objectfiles
$(OBJDIR)/%.o: $(SRC)/%.cc | dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $< -o $@

# Create directory for objects
dir:
	@mkdir -p $(OBJDIR)

# 'make clean' removes object files and memory dumps.
clean:
	rm -rf $(OBJDIR)/*.o *.gch core

# 'make zap' also removes the executable and backup files.
zap: clean
	rm -rf play *~