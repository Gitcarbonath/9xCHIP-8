#ifndef MEMORY_H
#define MEMORY_H
#define MEM_SIZE       4096
#define FONT_ADDR     0x50
#define FONT_SIZE      80
#define ROM_ADDR      0x200

typedef unsigned char  u8;
typedef unsigned short u16;

typedef struct {
    u8 data[MEM_SIZE];
} memory;

void mem_init(memory *mem);
u8   mem_read(const memory *mem, u16 addr);
void mem_write(memory *mem, u16 addr, u8 value);
u16  mem_read_opcode(const memory *mem, u16 addr);
int  mem_load_rom(memory *mem, const char *filename);

#endif