#include <stdint.h>
#include <string.h>
#include "stm32f4xx.h"
#include "ssd1306.h"
#include "core.h"
#include "games.h"
#include "inits.h"

enum games{ePong = 1, eTetris, eSpace_Invaders};

int main(void)
{
    // Включаем светодиод на PC13, чтобы увидеть что прошивка удалась
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
    GPIOC->MODER |= GPIO_MODER_MODER13_0;
    GPIOC->BSRR = GPIO_BSRR_BR13;         
    //____________________________________________________________________________

    // Инициализация железо
    GPIO_init();
    EXTI_init();
    SSD1306_Init();    

    Chip8 core;               // Создание ядра CHIP-8
    CHIP8_init(&core);        // Инициализация ядра
    
    int game = select_game(); // Вызов меню и выбор игры

    const uint8_t * game_ptr = nullptr;
    int game_sz = 0;
    switch (game) 
    {
        case ePong: 
            game_ptr = pong;
            game_sz = PONG_SIZE;
            break;
        case eTetris:
            game_ptr = tetris;
            game_sz = TETRIS_SIZE;
            break;
        case eSpace_Invaders:
            game_ptr = space_invaders;
            game_sz = SPACE_INVADERS_SIZE;
            break;
        default:
            break;
    }

    // Отправляем нашу игру в память CHIP-8
    memcpy(core.memory + START_ADDRESS, game_ptr, game_sz);

    while (1)
    {
        SSD1306_Clear();  // Очистка кадра 
        CHIP8_run(&core); 
        SSD1306_Update(); // Обновление кадра
    }
}


