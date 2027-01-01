CXX ?= g++
CC ?= gcc
LD ?= ld

CXXFLAGS := -m32 -std=c++17 -O2 -Wall -Wextra -Werror \
            -ffreestanding -fno-exceptions -fno-rtti -fno-stack-protector \
            -fno-pie -fno-pic -fno-builtin -fno-threadsafe-statics \
            -fno-use-cxa-atexit -fno-unwind-tables -fno-asynchronous-unwind-tables \
            -mno-mmx -mno-sse -mno-sse2 -mno-80387 \
            -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2

.PHONY: all clean iso
all: build/kernel.elf

build:
	mkdir -p build

build/main.o: kernel/main.cpp kernel/memory.hpp kernel/interrupts.hpp kernel/timer.hpp kernel/keyboard.hpp kernel/console.hpp kernel/heap.hpp kernel/tasks.hpp kernel/shell.hpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/memory.o: kernel/memory.cpp kernel/memory.hpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/interrupts.o: kernel/interrupts.cpp kernel/interrupts.hpp kernel/timer.hpp kernel/keyboard.hpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/timer.o: kernel/timer.cpp kernel/timer.hpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/keyboard.o: kernel/keyboard.cpp kernel/keyboard.hpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/console.o: kernel/console.cpp kernel/console.hpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/heap.o: kernel/heap.cpp kernel/heap.hpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/tasks.o: kernel/tasks.cpp kernel/tasks.hpp kernel/timer.hpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/shell.o: kernel/shell.cpp kernel/shell.hpp kernel/console.hpp kernel/memory.hpp kernel/heap.hpp kernel/timer.hpp kernel/tasks.hpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/boot.o: boot/boot.S | build
	$(CC) -m32 -ffreestanding -fno-pie -fno-pic -c $< -o $@

build/interrupts_stubs.o: kernel/interrupts.S | build
	$(CC) -m32 -ffreestanding -fno-pie -fno-pic -c $< -o $@

build/kernel.elf: build/boot.o build/interrupts_stubs.o build/main.o build/memory.o build/interrupts.o build/timer.o build/keyboard.o build/console.o build/heap.o build/tasks.o build/shell.o linker.ld
	$(LD) -m elf_i386 -T linker.ld -nostdlib -o $@ build/boot.o build/interrupts_stubs.o build/main.o build/memory.o build/interrupts.o build/timer.o build/keyboard.o build/console.o build/heap.o build/tasks.o build/shell.o

iso: build/kernel.elf
	mkdir -p build/iso/boot/grub
	cp build/kernel.elf build/iso/boot/kernel.elf
	cp iso/boot/grub/grub.cfg build/iso/boot/grub/grub.cfg
	grub-mkrescue -o build/VVFITT-OS.iso build/iso

clean:
	rm -rf build
