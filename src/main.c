#include <stdint.h>
#include <string.h>
#include "stm32f4xx.h"
#include "ssd1306.h"
#include "core.h"
#include "pong.h"
#include "inits.h"

extern key_state[];

static void WorkChip8(Chip8 * chip8);
enum games{ePong = 1, eTetris, eSpace_Invaders};

int main(void)
{
    // Включаем светодиод на PC13 (для проверки, что МК вообще ожил)
    // Плюс в целом удобно когда переводишь в режим прошивки (светодиод выключится)
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
    GPIOC->MODER |= GPIO_MODER_MODER13_0; // Output
    GPIOC->BSRR = GPIO_BSRR_BR13;         // Зажечь светодиод
    //____________________________________________________________________________


    // Инициализация железо
    GPIO_init();
    EXTI_init();
    SSD1306_Init();    

    Chip8 core;        // Создание ядра CHIP-8
    Chip8_Init(&core); // Инициализация ядра
    
    int select_game = Menu();
    // Кидаем нашу игру в память CHIP-8
    memcpy(core.memory + START_ADDRESS, space_invaders, SPACE_INVADERS_SIZE);

    while (1)
    {
        SSD1306_Clear();  // Очистка кадра 
        WorkChip8(&core); 
        SSD1306_Update(); // Обновление кадра
    }
}


void WorkChip8(Chip8 * chip8)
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

int Menu(void)
{ 
    int game = 1;

    while(1)
    {
        show_menu(game);
        
        // Перемещаем курсор выбора игры
        if (key_state[1] && game > 1) 
            game--;
        else if (key_state[0] && game < 3)
            game++;
        else if (key_state[2]) // Если выбрали, выходим из меню
            break;
    }
    return game;
}

void show_menu(int gm)
{
    int coordinate = gm * 10;

    SSD1306_Clear();
    SSD1306_WriteString(0, 10, "Pong", ON);
    SSD1306_WriteString(0, 20, "Tetris", ON);
    SSD1306_WriteString(0, 30, "Space invaders", ON);
    SSD1306_WriteChar(20, coordinate, "<", ON);
    SSD1306_Update();
}
