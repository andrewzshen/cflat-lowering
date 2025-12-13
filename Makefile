CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g
TARGET := lower 

SRC := $(wildcard *.cpp)
OBJ := $(SRC:.cpp=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CPP) $(CPPFLAGS) -o $@ $^

%.o: %.c
	$(CPP) $(CPPFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET) 
