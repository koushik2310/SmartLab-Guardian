//lcd_defines.h
//HD44780 Commands
#define CLEAR_LCD          0x01
#define RET_CUR_HOME       0x02
#define SHIFT_CUR_RIGHT    0x06
#define SHIFT_CUR_LEFT     0x07
#define DSP_OFF            0x08
#define DSP_ON_CUR_OFF     0x0c
#define DSP_ON_CUR_ON      0x0e
#define DSP_ON_CUR_BLK     0x0f
#define SHIFT_DSP_LEFT     0x10
#define SHIFT_DSP_RIGHT    0x14
#define MODE_8BIT_1LINE    0x30
#define MODE_4BIT_1LINE    0x20
#define MODE_8BIT_2LINE    0x38
#define MODE_4BIT_2LINE    0x28
#define GOTO_LINE1_POS0    0x80
#define GOTO_LINE2_POS0    0xc0
#define GOTO_LINE3_POS0    0x94
#define GOTO_LINE4_POS0    0xd4
#define GOTO_CGRAM_START   0x40

#define LCD_DATA      8 //P0.8(d0) - P0.15(d7)
#define LCD_RS			 16 //P0.16
#define LCD_RW			 18 //P0.18
#define LCD_EN			 17 //P0.17
