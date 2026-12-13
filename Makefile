CXX      ?= g++
CXXFLAGS ?= -O2 -std=c++17 -Wall -Wextra -Iinclude

SRC := src/w1_io.cpp src/w2_layout.cpp src/w3_stencil.cpp \
       src/w4_boundary.cpp src/w5_temporal.cpp

TARGET := build/stencil

.PHONY: all clean
all: $(TARGET)

$(TARGET): $(SRC) include/stencil.h
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(SRC) -o $@

clean:
	rm -f $(TARGET)
