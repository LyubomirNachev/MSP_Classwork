#include <driverlib.h>
#include "grlib.h"
#include "Crystalfontz128x128_ST7735.h"

Graphics_Context g_sContext;

void initClock()
{
    CS_setDCOFreq(CS_DCORSEL_1, CS_DCOFSEL_4);
    CS_initClockSignal(CS_SMCLK, CS_DCOCLK_SELECT, CS_CLOCK_DIVIDER_1);
}

void initLCD()
{
    Crystalfontz128x128_Init();
    Crystalfontz128x128_SetOrientation(LCD_ORIENTATION_UP);

    Graphics_initContext(&g_sContext, &g_sCrystalfontz128x128);

    Graphics_setBackgroundColor(&g_sContext, GRAPHICS_COLOR_WHITE);
    GrContextFontSet(&g_sContext, &g_sFontFixed6x8);
    Graphics_clearDisplay(&g_sContext);
}

void drawCharacter()
{

    Graphics_Rectangle head = {55, 15, 73, 43};

    // Head (square)
    Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_ORANGE);
    Graphics_fillRectangle(&g_sContext, &head);

    // Eyes
    Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_WHITE);
    Graphics_fillCircle(&g_sContext, 58, 28, 4);
    Graphics_fillCircle(&g_sContext, 70, 28, 4);

    Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_BLACK);
    Graphics_fillCircle(&g_sContext, 58, 28, 2);
    Graphics_fillCircle(&g_sContext, 70, 28, 2);

    // Mouth
    Graphics_drawLine(&g_sContext, 58, 36, 70, 36);

    // Body
    Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_ORANGE);
    Graphics_Rectangle body = {55, 45, 73, 90};
    Graphics_fillRectangle(&g_sContext, &body);

    //Pregnant belly
    Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_ORANGE);
    Graphics_fillCircle(&g_sContext, 64, 68, 15);

    // Arms
    Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_BLACK);
    Graphics_drawLine(&g_sContext, 55, 55, 40, 70);
    Graphics_drawLine(&g_sContext, 73, 55, 90, 70);

    Graphics_setForegroundColor(&g_sContext, 0x4A2A); // dark brown

    // thin filled triangle bat (tip toward body)
    Graphics_drawLine(&g_sContext, 85, 65, 115, 95);
    Graphics_drawLine(&g_sContext, 85, 65, 114, 96);
    Graphics_drawLine(&g_sContext, 85, 65, 113, 97);
    Graphics_drawLine(&g_sContext, 85, 65, 112, 98);

    // Legs
    Graphics_drawLine(&g_sContext, 60, 90, 55, 115);
    Graphics_drawLine(&g_sContext, 68, 90, 73, 115);

    // Feet
    Graphics_drawLine(&g_sContext, 50, 115, 60, 115);
    Graphics_drawLine(&g_sContext, 70, 115, 80, 115);

    // speech bubble background
    Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_WHITE);
    Graphics_fillCircle(&g_sContext, 25, 25, 18);

    // speech bubble outline
    Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_BLACK);
    Graphics_drawCircle(&g_sContext, 25, 25, 18);

    // small bubble tail pointing toward character
    Graphics_drawLine(&g_sContext, 35, 35, 45, 35);
    Graphics_drawLine(&g_sContext, 33, 35, 43, 35);

    // text "67"
    Graphics_drawStringCentered(&g_sContext, (int8_t *)"67", AUTO_STRING_LENGTH, 25, 25, OPAQUE_TEXT);
}

void animateBat()
{
    int i;

    while(1)
    {
        // raise bat toward head
        for(i = 0; i < 55; i++)
        {
            // erase old bat
            Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_WHITE);
            Graphics_drawLine(&g_sContext, 85,65,115,95-i);
            Graphics_drawLine(&g_sContext, 85,65,114,96-i);
            Graphics_drawLine(&g_sContext, 85,65,113,97-i);
            Graphics_drawLine(&g_sContext, 85,65,112,98-i);

            // draw new bat slightly higher
            Graphics_setForegroundColor(&g_sContext, 0x4A2A);
            Graphics_drawLine(&g_sContext, 85,65,115,95-(i+1));
            Graphics_drawLine(&g_sContext, 85,65,114,96-(i+1));
            Graphics_drawLine(&g_sContext, 85,65,113,97-(i+1));
            Graphics_drawLine(&g_sContext, 85,65,112,98-(i+1));

            __delay_cycles(1000);
        }

        // lower bat back
        for(i = 55; i > 0; i--)
        {
            Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_WHITE);
            Graphics_drawLine(&g_sContext, 85,65,115,95-i);
            Graphics_drawLine(&g_sContext, 85,65,114,96-i);
            Graphics_drawLine(&g_sContext, 85,65,113,97-i);
            Graphics_drawLine(&g_sContext, 85,65,112,98-i);

            Graphics_setForegroundColor(&g_sContext, 0x4A2A);
            Graphics_drawLine(&g_sContext, 85,65,115,95-(i-1));
            Graphics_drawLine(&g_sContext, 85,65,114,96-(i-1));
            Graphics_drawLine(&g_sContext, 85,65,113,97-(i-1));
            Graphics_drawLine(&g_sContext, 85,65,112,98-(i-1));

            __delay_cycles(1000);
        }
    }
}

void init()
{
    WDT_A_hold(WDT_A_BASE);
    PMM_unlockLPM5();

    initClock();
    initLCD();
}

int main(void)
{
    init();

    drawCharacter();
    animateBat();

    while(1)
    {
        __no_operation();
    }
}
