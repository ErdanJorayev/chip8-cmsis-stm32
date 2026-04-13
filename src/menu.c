#include "ssd1306.h"

extern bool key_state[];

static void show_menu(int gm)
{
    int coordinate = gm * 10;

    SSD1306_Clear();
    SSD1306_WriteString(0, 10, "Pong", ON);
    SSD1306_WriteString(0, 20, "Tetris", ON);
    SSD1306_WriteString(0, 30, "Space invaders", ON);
    SSD1306_WriteChar(20, coordinate, '<', ON);
    SSD1306_Update();
}

int select_game(void)
{ 
    int game = 1;

    while(1)
    {
        show_menu(game);
        
        // Перемещаем курсор выбора игры
        if (key_state[1] && (game > 1)) 
            game--;
        else if (key_state[0] && (game < 3))
            game++;
        else if (key_state[2]) // Если выбрали игру, выходим из меню
            break;
    }
    return game;
}
