#include <stdint.h>
#include <string.h>

// Function declarations
void scroll_screen();
void print_string(const char* str);
void reboot();
int strcmp(const char* a, const char* b);
void evaluate_expression(const char* expr);

// Multiboot header for GRUB
__attribute__((section(".multiboot")))
unsigned int multiboot_header[] = {
    0x1BADB002,
    0x00000003,
    -(0x1BADB002 + 0x00000003)
};

// VGA text buffer
char* const VIDEO_MEMORY = (char*)0xb8000;
int cursor = 0;
int shift_pressed = 0;

// I/O port access
uint8_t inb(uint16_t port) {
    uint8_t result;
    __asm__ volatile ("inb %1, %0" : "=a"(result) : "d"(port));
    return result;
}

// Print character to screen
void print_char(char c) {
    if (c == '\n') {
        cursor = ((cursor / 80) + 1) * 80;
    } else {
        VIDEO_MEMORY[cursor * 2] = c;
        VIDEO_MEMORY[cursor * 2 + 1] = 0x07;
        cursor++;
    }
    if (cursor >= 80 * 25) scroll_screen();
}

// Scroll screen up one line
void scroll_screen() {
    for (int i = 0; i < 24 * 80 * 2; ++i)
        VIDEO_MEMORY[i] = VIDEO_MEMORY[i + 160];
    for (int i = 24 * 80 * 2; i < 25 * 80 * 2; ++i)
        VIDEO_MEMORY[i] = 0;
    cursor -= 80;
}

// Clear screen
void clear_screen() {
    for (int i = 0; i < 80 * 25 * 2; ++i)
        VIDEO_MEMORY[i] = 0;
    cursor = 0;
}

// Scancode to ASCII map with Shift support
char scancode_to_ascii(uint8_t scancode, int shift) {
    static const char map[128] = {
        0,  27, '1','2','3','4','5','6','7','8','9','0','-','=', '\b',
        '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n', 0,
        'a','s','d','f','g','h','j','k','l',';','\'','`', 0, '\\',
        'z','x','c','v','b','n','m',',','.','/', 0, '*', 0, ' ',
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    };

    static const char shift_map[128] = {
        0,  27, '!','@','#','$','%','^','&','*','(',')','_','+', '\b',
        '\t','Q','W','E','R','T','Y','U','I','O','P','{','}','\n', 0,
        'A','S','D','F','G','H','J','K','L',':','"','~', 0, '|',
        'Z','X','C','V','B','N','M','<','>','?', 0, '*', 0, ' ',
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    };

    if (scancode < 128)
        return shift ? shift_map[scancode] : map[scancode];
    return 0;
}

// Read scancode from keyboard
uint8_t read_scancode() {
    while (!(inb(0x64) & 1));
    return inb(0x60);
}

// Paging setup
uint32_t page_directory[1024] __attribute__((aligned(4096)));
uint32_t page_table[1024] __attribute__((aligned(4096)));

void setup_paging() {
    for (int i = 0; i < 1024; i++)
        page_table[i] = (i * 0x1000) | 3;
    page_directory[0] = ((uint32_t)page_table) | 3;

    __asm__ volatile ("mov %0, %%cr3" :: "r"(page_directory));
    uint32_t cr0;
    __asm__ volatile ("mov %%cr0, %0" : "=r"(cr0));
    cr0 |= 0x80000000;
    __asm__ volatile ("mov %0, %%cr0" :: "r"(cr0));
}

// Print string
void print_string(const char* str) {
    while (*str) print_char(*str++);
}

// Compare strings
int strcmp(const char* a, const char* b) {
    while (*a && (*a == *b)) {
        a++; b++;
    }
    return *(unsigned char*)a - *(unsigned char*)b;
}

// Reboot system
void reboot() {
    uint8_t good = 0x02;
    while (good & 0x02) good = inb(0x64);
    __asm__ volatile ("outb %0, %1" :: "a"((uint8_t)0xFE), "Nd"(0x64));
}

// Evaluate simple arithmetic expression
void evaluate_expression(const char* expr) {
    int a = 0, b = 0;
    char op = 0;
    int i = 0;

    while (expr[i] == ' ') i++;
    while (expr[i] >= '0' && expr[i] <= '9') a = a * 10 + (expr[i++] - '0');
    while (expr[i] == ' ') i++;
    op = expr[i++];
    while (expr[i] == ' ') i++;
    while (expr[i] >= '0' && expr[i] <= '9') b = b * 10 + (expr[i++] - '0');

    int result = 0;
    if (op == '+') result = a + b;
    else if (op == '-') result = a - b;
    else if (op == '*') result = a * b;
    else if (op == '/') result = b ? a / b : 0;
    else {
        print_string("Invalid operator\n");
        return;
    }

    char buffer[32];
    int pos = 0;
    if (result == 0) buffer[pos++] = '0';
    else {
        int temp = result;
        char rev[32];
        int rpos = 0;
        while (temp > 0) rev[rpos++] = '0' + (temp % 10), temp /= 10;
        while (rpos > 0) buffer[pos++] = rev[--rpos];
    }
    buffer[pos] = '\0';
    print_string(buffer);
    print_char('\n');
}
// Simple shell
void shell() {
    char input[128];
    int index = 0;
    print_char('>');

    while (1) {
        uint8_t sc = read_scancode();

        // Track Shift key state
        if (sc == 0x2A || sc == 0x36) {
            shift_pressed = 1;
            continue;
        }
        if (sc == 0xAA || sc == 0xB6) {
            shift_pressed = 0;
            continue;
        }

        char c = scancode_to_ascii(sc, shift_pressed);

        if (c == '\n') {
            input[index] = '\0';
            print_char('\n');

            // Parse command and argument
            char* ptr = input;
            while (*ptr == ' ') ptr++;
            char* command = ptr;
            char* arg = NULL;
            for (int i = 0; ptr[i]; i++) {
                if (ptr[i] == ' ') {
                    ptr[i] = '\0';
                    arg = &ptr[i + 1];
                    break;
                }
            }

            if (strcmp(command, "help") == 0) {
                print_string("Commands: help, clear, reboot, bc\n");
            } else if (strcmp(command, "clear") == 0) {
                clear_screen();
            } else if (strcmp(command, "reboot") == 0) {
                reboot();
            } else if (strcmp(command, "bc") == 0) {
                if (arg) evaluate_expression(arg);
                else print_string("Usage: bc <expression>\n");
            } else {
                print_string("Unknown command\n");
            }

            index = 0;
            print_char('>');
        } else if (c == '\b') {
            if (index > 0) {
                index--;
                cursor--;
                VIDEO_MEMORY[cursor * 2] = ' ';
                VIDEO_MEMORY[cursor * 2 + 1] = 0x07;
            }
        } else if (c && index < sizeof(input) - 1) {
            input[index++] = c;
            print_char(c);
        }
    }
}

// Kernel entry point
void main() {
    clear_screen();
    print_string("MicroKernel Support bc Calculator!\n");
    setup_paging();
    shell();
}

