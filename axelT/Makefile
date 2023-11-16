CC=g++
CCFLAGS=-std=c++17 -Wall -Wextra
LDFLAGS=-lsfml-window -lsfml-graphics -lsfml-system

SRCS := move.cc omegatroll.cc

outs := $(patsubst %.cc,%,$(SRCS))

all: $(outs)

# Pattern rule to build each output file
%: %.cc
	$(CC) $(CCFLAGS) $< -o $@ $(LDFLAGS)

clean:
	rm -f $(outs)

