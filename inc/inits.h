#ifndef INITS_H
#define INITS_H

void GPIO_init(void);
void EXTI_init(void);
void Init_Chip8(Chip8 * chip8);

void HandleInput(Chip8 * chip8);

int select_game(void);
void Run_Chip8(Chip8 * chip8);


#endif