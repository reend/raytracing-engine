.PHONY: all configure build run clean

all: run

configure:
	cmake -S . -B build -G Ninja

build: configure
	cmake --build build --parallel

run: build
	./build/raytracing-engine

clean:
	rm -rf build