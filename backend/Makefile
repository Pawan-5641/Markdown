# Makefile for Markdown Compiler Backend

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

# Source files
SRCS = main.cpp lexer.cpp parser.cpp codegen.cpp

# Header files
HEADERS = ast.h lexer.h parser.h codegen.h

# Output binary name
TARGET = mdcompiler

all: $(TARGET)

$(TARGET): $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean