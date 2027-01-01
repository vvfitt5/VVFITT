CXX ?= g++
CC ?= gcc
LD ?= ld

CXXFLAGS := -m32 -std=c++17 -O2 -Wall -Wextra -Werror \
            -ffreestanding -fno-exceptions -fno-rtti -fno-stack-protector \
            -fno-pie -fno-pic -fno-builtin -fno-threadsafe-statics \
            -fno-use-cxa-atexit -fno-unwind-tables -fno-asynchronous-unwind-tables \
            -mno-mmx -mno-sse -mno-sse2 -mno-80387 \
            -mpreferred-stack-boundary=2 -mincoming-stack-boundary=2

OBJECTS := build/boot.o build/interrupts_stubs.o build/main.o build/memory.o \
           build/interrupts.o build/timer.o build/keyboard.o build/mouse.o \
           build/console.o build/graphics.o build/desktop.o build/heap.o \
           build/tasks.o build/shell.o

.PHONY: all clean iso
all: build/kernel.elf

build:
	mkdir -p build

build/%.o: kernel/%.cpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/boot.o: boot/boot.S | build
	$(CC) -m32 -ffreestanding -fno-pie -fno-pic -c $< -o $@

build/interrupts_stubs.o: kernel/interrupts.S | build
	$(CC) -m32 -ffreestanding -fno-pie -fno-pic -c $< -o $@

build/kernel.elf: $(OBJECTS) linker.ld
	$(LD) -m elf_i386 -T linker.ld -nostdlib -o $@ $(OBJECTS)

iso: build/kernel.elf
	mkdir -p build/iso/boot/grub
	cp build/kernel.elf build/iso/boot/kernel.elf
	cp iso/boot/grub/grub.cfg build/iso/boot/grub/grub.cfg
	grub-mkrescue -o build/VVFITT-OS.iso build/iso

clean:
	rm -rf build
