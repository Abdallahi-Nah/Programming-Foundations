CXX = g++
HEADERS = $(shell find libraries -name "*.h")

.PHONY: all run test clean

all: build/bank

build/bank: main.cpp $(HEADERS)
	@mkdir -p build
	$(CXX) main.cpp -o $@

build/test_input_validate: tests/test_input_validate.cpp $(HEADERS)
	@mkdir -p build
	$(CXX) $< -o $@

run: build/bank
	./build/bank

test: build/test_input_validate
	./build/test_input_validate

clean:
	rm -rf build
