#include <stdio.h>
#include <driverlib.h>
#include "grlib.h"
#include "Crystalfontz128x128_ST7735.h"

Graphics_Context g_sContext;

void init_clock_system(void)
{
    CS_setDCOFreq(CS_DCORSEL_1, CS_DCOFSEL_4); // 16 MHz
    CS_initClockSignal(CS_SMCLK, CS_DCOCLK_SELECT, CS_CLOCK_DIVIDER_1);
}

void init_lcd(void)
{
    Crystalfontz128x128_Init();
    Crystalfontz128x128_SetOrientation(LCD_ORIENTATION_UP);

    Graphics_initContext(&g_sContext, &g_sCrystalfontz128x128);

    Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_BLACK);
    Graphics_setBackgroundColor(&g_sContext, GRAPHICS_COLOR_WHITE);

    GrContextFontSet(&g_sContext, &g_sFontFixed6x8);

    Graphics_clearDisplay(&g_sContext);
}

void draw_smiley(void)
{
    // Face (yellow circle)
    Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_YELLOW);
    Graphics_fillCircle(&g_sContext, 64, 64, 40);

    // Eyes (black)
    Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_BLACK);
    Graphics_fillCircle(&g_sContext, 50, 50, 5);
    Graphics_fillCircle(&g_sContext, 78, 50, 5);

    // Smile (lines)
    Graphics_drawLine(&g_sContext, 45, 80, 83, 80);
    Graphics_drawLine(&g_sContext, 62, 60, 67, 65);
    Graphics_drawLine(&g_sContext, 66, 60, 61, 65);
}

void init(void)
{
    WDT_A_hold(WDT_A_BASE);

    PMM_unlockLPM5();

    FRAMCtl_configureWaitStateControl(FRAMCTL_ACCESS_TIME_CYCLES_1);

    init_clock_system();
    init_lcd();
}

void main(void)
{
    init();

    draw_smiley();

    while(1)
    {
        __no_operation();
    }
}
