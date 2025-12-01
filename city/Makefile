# Simple build for the City Drive project

CXX      ?= g++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -pedantic

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
	LDFLAGS ?= -framework OpenGL -framework GLUT
else
	LDFLAGS ?= -lglut -lGL -lGLU
endif

SRCS = a2.cc scene.cpp city.cpp car.cpp lights.cpp camera.cpp
OBJS = $(SRCS:.cc=.o)
BIN  = city

all: $(BIN)

$(BIN): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

%.o: %.cc
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: clean
clean:
	$(RM) $(OBJS) $(BIN)
