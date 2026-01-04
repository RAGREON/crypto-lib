# Compiler and Flags
CXX := g++
CXXFLAGS := -std=c++20 -Wall -Iinclude -O2

# Source and object files
SRC := src/crypto_policies.cpp
OBJ := $(SRC:.cpp=.o)

# LIBRARY NAME
LIB := libcrypto.a

# Default Targets
all: $(LIB)

# Build and output files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Build static library
$(LIB): $(OBJ)
	ar rcs $@ $^

# Clean all build artifacts
.PHONY: clean main
clean:
	rm -rf src/*.o

main:
	$(CXX) $(CXXFLAGS) main.cpp -L. -lcrypto -o main.exe

