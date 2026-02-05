#ifndef BH1750_H
#define BH1750_H

#include "main.h"

#define BH1750_I2C_ADDRESS 0x46

#define BH1750_POWER_ON    0x01
#define BH1750_POWER_DOWN  0x00
#define BH1750_RESET       0x07
#define BH1750_CONT_H_RES  0x10  // Continuous H-Resolution Mode (1 lx)
#define BH1750_CONT_H_RES2 0x11  // Continuous H-Resolution Mode2 (0.5 lx)
#define BH1750_CONT_L_RES  0x13  // Continuous L-Resolution Mode (4 lx)
#define BH1750_ONE_H_RES   0x20  // One Time H-Resolution Mode
#define BH1750_ONE_H_RES2  0x21  // One Time H-Resolution Mode2
#define BH1750_ONE_L_RES   0x23  // One Time L-Resolution Mode

void BH1750_Init(void);
float BH1750_ReadLight(void);

#endif
