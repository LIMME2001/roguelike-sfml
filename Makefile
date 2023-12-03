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
CCFLAGS=-std=c++17 -Wall -Wextra
LDFLAGS=-lsfml-window -lsfml-graphics -lsfml-system -lsfml-audio

# Object modules
OBJECTS =  $(OBJDIR)/Dynamic.o  $(OBJDIR)/Game.o  $(OBJDIR)/main.o  \
$(OBJDIR)/Menu.o $(OBJDIR)/Player.o $(OBJDIR)/State.o $(OBJDIR)/Projectile.o \
$(OBJDIR)/Element.o $(OBJDIR)/Xp.o $(OBJDIR)/Runner.o $(OBJDIR)/Shooter.o $(OBJDIR)/TextureManager.o \
$(OBJDIR)/Static.o $(OBJDIR)/Obstacle.o $(OBJDIR)/SoundManager.o  $(OBJDIR)/Enemy.o \

# Main objetice - created with 'make' or 'make main'.
game: $(OBJECTS) Makefile
	$(CCC) -I$(IDIR) $(CCFLAGS) -o game $(OBJECTS) $(LDFLAGS)

# Part objectives
$(OBJDIR)/Enemy.o:  $(SRC)/Enemy.cc dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/Enemy.cc -o $(OBJDIR)/Enemy.o

$(OBJDIR)/Runner.o:  $(SRC)/Runner.cc dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/Runner.cc -o $(OBJDIR)/Runner.o

$(OBJDIR)/Shooter.o:  $(SRC)/Shooter.cc dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/Shooter.cc -o $(OBJDIR)/Shooter.o

$(OBJDIR)/Xp.o:  $(SRC)/Xp.cc dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/Xp.cc -o $(OBJDIR)/Xp.o

$(OBJDIR)/Dynamic.o:  $(SRC)/Dynamic.cc dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/Dynamic.cc -o $(OBJDIR)/Dynamic.o

$(OBJDIR)/Game.o:  $(SRC)/Game.cc dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/Game.cc -o $(OBJDIR)/Game.o

$(OBJDIR)/main.o:  $(SRC)/main.cc dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/main.cc -o $(OBJDIR)/main.o

$(OBJDIR)/Menu.o:  $(SRC)/Menu.cc dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/Menu.cc -o $(OBJDIR)/Menu.o

$(OBJDIR)/Element.o:  $(SRC)/Element.cc dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/Element.cc -o $(OBJDIR)/Element.o

$(OBJDIR)/Player.o:  $(SRC)/Player.cc dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/Player.cc -o $(OBJDIR)/Player.o

$(OBJDIR)/State.o:  $(SRC)/State.cc dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/State.cc -o $(OBJDIR)/State.o

$(OBJDIR)/Projectile.o:  $(SRC)/Projectile.cc dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/Projectile.cc -o $(OBJDIR)/Projectile.o

$(OBJDIR)/TextureManager.o:  $(SRC)/TextureManager.cc dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/TextureManager.cc -o $(OBJDIR)/TextureManager.o

$(OBJDIR)/SoundManager.o:  $(SRC)/SoundManager.cc dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/SoundManager.cc -o $(OBJDIR)/SoundManager.o

$(OBJDIR)/Static.o:  $(SRC)/Static.cc dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/Static.cc -o $(OBJDIR)/Static.o

$(OBJDIR)/Obstacle.o:  $(SRC)/Obstacle.cc dir
	$(CCC) -I$(IDIR) $(CCFLAGS) -c $(SRC)/Obstacle.cc -o $(OBJDIR)/Obstacle.o


dir:
	@mkdir -p $(OBJDIR)

# 'make clean' removes object files and memory dumps.
clean:
	rm -rf $(OBJDIR)/*.o *.gch core

# 'make zap' also removes the executable and backup files.
zap: clean
	rm -rf game *~