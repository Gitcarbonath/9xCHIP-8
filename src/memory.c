<<<<<<< Updated upstream
#include <stdio.h>
#include <string.h>
#include "memory.h"

//CHIP-8 fontset implementation, vertically goes from 0 to F
static const u8 chip8_fontset[FONT_SIZE] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0,
    0x20, 0x60, 0x20, 0x20, 0x70,
    0xF0, 0x10, 0xF0, 0x80, 0xF0,
    0xF0, 0x10, 0xF0, 0x10, 0xF0,
    0x90, 0x90, 0xF0, 0x10, 0x10,
    0xF0, 0x80, 0xF0, 0x10, 0xF0,
    0xF0, 0x80, 0xF0, 0x90, 0xF0,
    0xF0, 0x10, 0x20, 0x40, 0x40,
    0xF0, 0x90, 0xF0, 0x90, 0xF0,
    0xF0, 0x90, 0xF0, 0x10, 0xF0,
    0xF0, 0x90, 0xF0, 0x90, 0x90,
    0xE0, 0x90, 0xE0, 0x90, 0xE0,
    0xF0, 0x80, 0x80, 0x80, 0xF0,
    0xE0, 0x90, 0x90, 0x90, 0xE0,
    0xF0, 0x80, 0xF0, 0x80, 0xF0,
    0xF0, 0x80, 0xF0, 0x80, 0x80 
};

void mem_init(memory *mem) {
    memset(mem->data, 0, MEM_SIZE);
    memcpy(&mem->data[FONT_ADDR], chip8_fontset, FONT_SIZE);
}

u8 mem_read(const memory *mem, u16 addr) {
    //return mem->data[addr]; //Direct access without bounds checking
    return mem->data[addr & 0x0FFF]; //AND operation to ensure address wraps around within 0x000 to 0xFFF
}

void mem_write(memory *mem, u16 addr, u8 value) {
    //mem->data[addr] = value; //Direct access without bounds checking
    mem->data[addr & 0x0FFF] = value;
}

//Big endian read
u16 mem_read_opcode(const memory *mem, u16 addr) {
    u8 high = mem_read(mem, addr);
    u8 low  = mem_read(mem, (u16)(addr + 1));
    return (u16)((high << 8) | low);
}

int mem_load_rom(memory *mem, const char *filename) {
    FILE *file = fopen(filename, "rb");
    long file_size;
    size_t max_size = MEM_SIZE - ROM_ADDR; // 4096 - 512 = 3584 bytes
    size_t bytes_read;

    if (!file) {
        return -1; // Could not open file
    }

    fseek(file, 0, SEEK_END); //Find size of file
    file_size = ftell(file);
    rewind(file);

    if (file_size <= 0 || (size_t)file_size > max_size) { //File validity
        fclose(file);
        return -1;
    }

    // Copy the ROM bytes directly into mem->data starting at 0x200
    bytes_read = fread(&mem->data[ROM_ADDR], 1, (size_t)file_size, file);
    fclose(file);

    if (bytes_read != (size_t)file_size) {
        return -1; // Read failed
    }

    return 0;
=======
#include <stdio.h>
#include <string.h>
#include "memory.h"

//CHIP-8 fontset implementation, vertically goes from 0 to F
static const u8 chip8_fontset[FONT_SIZE] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0,
    0x20, 0x60, 0x20, 0x20, 0x70,
    0xF0, 0x10, 0xF0, 0x80, 0xF0,
    0xF0, 0x10, 0xF0, 0x10, 0xF0,
    0x90, 0x90, 0xF0, 0x10, 0x10,
    0xF0, 0x80, 0xF0, 0x10, 0xF0,
    0xF0, 0x80, 0xF0, 0x90, 0xF0,
    0xF0, 0x10, 0x20, 0x40, 0x40,
    0xF0, 0x90, 0xF0, 0x90, 0xF0,
    0xF0, 0x90, 0xF0, 0x10, 0xF0,
    0xF0, 0x90, 0xF0, 0x90, 0x90,
    0xE0, 0x90, 0xE0, 0x90, 0xE0,
    0xF0, 0x80, 0x80, 0x80, 0xF0,
    0xE0, 0x90, 0x90, 0x90, 0xE0,
    0xF0, 0x80, 0xF0, 0x80, 0xF0,
    0xF0, 0x80, 0xF0, 0x80, 0x80 
};

void mem_init(memory *mem) {
    memset(mem->data, 0, MEM_SIZE);
    memcpy(&mem->data[FONT_ADDR], chip8_fontset, FONT_SIZE);
}

u8 mem_read(const memory *mem, u16 addr) {
    //return mem->data[addr]; //Direct access without bounds checking
    return mem->data[addr & 0x0FFF]; //AND operation to ensure address wraps around within 0x000 to 0xFFF
}

void mem_write(memory *mem, u16 addr, u8 value) {
    //mem->data[addr] = value; //Direct access without bounds checking
    mem->data[addr & 0x0FFF] = value;
}

//Big endian read
u16 mem_read_opcode(const memory *mem, u16 addr) {
    u8 high = mem_read(mem, addr);
    u8 low  = mem_read(mem, (u16)(addr + 1));
    return (u16)((high << 8) | low);
}

int mem_load_rom(memory *mem, const char *filename) {
    FILE *file = fopen(filename, "rb");
    long file_size;
    size_t max_size = MEM_SIZE - ROM_ADDR; // 4096 - 512 = 3584 bytes
    size_t bytes_read;

    if (!file) {
        return -1; // Could not open file
    }

    fseek(file, 0, SEEK_END); //Find size of file
    file_size = ftell(file);
    rewind(file);

    if (file_size <= 0 || (size_t)file_size > max_size) { //File validity
        fclose(file);
        return -1;
    }

    // Copy the ROM bytes directly into mem->data starting at 0x200
    bytes_read = fread(&mem->data[ROM_ADDR], 1, (size_t)file_size, file);
    fclose(file);

    if (bytes_read != (size_t)file_size) {
        return -1; // Read failed
    }

    return 0;
>>>>>>> Stashed changes
}