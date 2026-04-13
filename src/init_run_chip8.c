#include "core.h"
#include "stm32f4xx.h"
#include <string.h>
#include "pong.h"
#include "inits.h"
#include "ssd1306.h"

void Init_Chip8(Chip8 * chip8) 
{
    // Зануляем все поля структуры CHIP-8
    memset(chip8, 0, sizeof(*chip8)); 

    // С этого адреса начинается программа для CHIP-8
    chip8->pc = START_ADDRESS;        

    // Копируем шрифтовой набор в ОЗУ
    memcpy(&chip8->memory[FONTSET_START_ADDRESS], fontset, sizeof(fontset));
}

void Run_Chip8(Chip8 * chip8)
{
    HandleInput(chip8);

    // Выполняем 8 команд чипа
    for (size_t i = 0; i < 8; i++) 
        Chip8_Cycle(chip8);
        
    // Уменьшаем таймер ожидание
    if (chip8->delay_timer > 0) 
        chip8->delay_timer--;

    // Уменьшаем таймер звука
    if (chip8->sound_timer > 0) 
        chip8->sound_timer--;

    // Рисуем в экране
    for (size_t y = 0; y < 32; y++) 
    {
        for (size_t x = 0; x < 64; x++)
        { 
            if (chip8->video[y * 64 + x] != 0) 
            {
                uint8_t screen_x = x * 2;
                uint8_t screen_y = y * 2;

                // Рисуем квадрат 2x2 пикселя
                SSD1306_DrawPixel(screen_x,     screen_y,     ON);
                SSD1306_DrawPixel(screen_x + 1, screen_y,     ON);
                SSD1306_DrawPixel(screen_x,     screen_y + 1, ON);
                SSD1306_DrawPixel(screen_x + 1, screen_y + 1, ON);
            }
        }
    }    
}
