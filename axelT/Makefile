#
# Makefile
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
CCFLAGS = -std=c++17 -Wall -Wextra 

LDFLAGS = -lsfml-window -lsfml-graphics -lsfml-system

# file which contains the main function
#MAINFILE := main.cpp

# Object modules
OBJECTS =  $(OBJDIR)/drawtime.o  $(OBJDIR)/move.o  $(OBJDIR)/omegatroll.o \
$(OBJDIR)/platformer.o $(OBJDIR)/jumper.o
EXECS = $(patsubst objdir/%.o,%,$(OBJECTS))
# Main objetics - created with 'make' or 'make main'.
#main: $(OBJECTS) Makefile 
#	$(CCC) -I$(IDIR) $(CCFLAGS) -o main $(OBJECTS) $(LDFLAGS)

all: move drawtime omegatroll shootcircle bouncecircle bouncesprite platformer jumper twopuzzle

twopuzzle: $(OBJDIR)/twopuzzle.o
	$(CCC) $(OBJDIR)/twopuzzle.o -o $@ $(LDFLAGS)

jumper: $(OBJDIR)/jumper.o
	$(CCC) $(OBJDIR)/jumper.o -o $@ $(LDFLAGS)

platformer: $(OBJDIR)/platformer.o
	$(CCC) $(OBJDIR)/platformer.o -o $@ $(LDFLAGS)

bouncesprite: $(OBJDIR)/bouncesprite.o
	$(CCC) $(OBJDIR)/bouncesprite.o -o $@ $(LDFLAGS)

bouncecircle: $(OBJDIR)/bouncecircle.o
	$(CCC) $(OBJDIR)/bouncecircle.o -o $@ $(LDFLAGS)

shootcircle: $(OBJDIR)/shootcircle.o
	$(CCC) $(OBJDIR)/shootcircle.o -o $@ $(LDFLAGS)

drawtime: $(OBJDIR)/drawtime.o
	$(CCC) $(OBJDIR)/drawtime.o -o $@ $(LDFLAGS)

move: $(OBJDIR)/move.o
	$(CCC) $(OBJDIR)/move.o -o $@ $(LDFLAGS)

omegatroll: $(OBJDIR)/omegatroll.o
	$(CCC) $(OBJDIR)/omegatroll.o -o $@ $(LDFLAGS)

# Part objectives
$(OBJDIR)/twopuzzle.o: $(SRC)/twopuzzle.cc dir
	@$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/twopuzzle.cc -o $(OBJDIR)/twopuzzle.o

$(OBJDIR)/jumper.o: $(SRC)/jumper.cc dir
	@$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/jumper.cc -o $(OBJDIR)/jumper.o

$(OBJDIR)/platformer.o: $(SRC)/platformer.cc dir
	@$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/platformer.cc -o $(OBJDIR)/platformer.o

$(OBJDIR)/bouncesprite.o: $(SRC)/bouncesprite.cc dir
	@$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/bouncesprite.cc -o $(OBJDIR)/bouncesprite.o

$(OBJDIR)/bouncecircle.o: $(SRC)/bouncecircle.cc dir
	@$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/bouncecircle.cc -o $(OBJDIR)/bouncecircle.o

$(OBJDIR)/shootcircle.o: $(SRC)/shootcircle.cc dir
	@$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/shootcircle.cc -o $(OBJDIR)/shootcircle.o

$(OBJDIR)/drawtime.o: $(SRC)/drawtime.cc dir
	@$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/drawtime.cc -o $(OBJDIR)/drawtime.o

$(OBJDIR)/move.o: $(SRC)/move.cc dir
	@$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/move.cc -o $(OBJDIR)/move.o

$(OBJDIR)/omegatroll.o: $(SRC)/omegatroll.cc dir
	@$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/omegatroll.cc -o $(OBJDIR)/omegatroll.o

dir:
	@mkdir -p $(OBJDIR)

# 'make clean' removes object files and memory dumps.
clean:
	rm -rf $(OBJDIR)/*.o *.gch core

# 'make zap' also removes the executable and backup files.
zap: clean
	rm -rf $(EXECS) *~

