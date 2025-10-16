/*#############################################################
 Driver name	 : HD44780_F3.c
 Author			 : Grant Phillips / Revised by Allan Smith/Rudy Hofer for Atollic Truestudio
 Date Modified   : 12/21/2016
 Compiler        : Atollic TrueStudio
 Tested On       : STM32F3-Discovery/STM32L432 Nucleo32

 Description	 : Provides a library to access a HD44780-based
 character LCD module.

 Requirements    : * STM32F3-Discovery Board/STM32L432 Nucleo32
 * Define the custom configurations on line
 80 to 112 in this file.

 Functions		 :HD44780_GotoXY(0, 1);
 HD44780_Init
 HD44780_ClrScr
 HD44780_GotoXY
 HD44780_PutStr
 HD44780_PutChar

 Special Note(s) : NONE
 ##############################################################*/

#include "HD44780_F3.h"


void GPIO_SetBits(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin) {
	HAL_GPIO_WritePin(GPIOx, GPIO_Pin, GPIO_PIN_SET);
}

void GPIO_ResetBits(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin) {
	HAL_GPIO_WritePin(GPIOx, GPIO_Pin, GPIO_PIN_RESET);
}

/* Function used from the CooCox HD44780 library */
/********************************************************************************************/
void hd44780_wr_hi_nibble(unsigned char data) {
	if (data & 0x10) {
		GPIO_SetBits( HD44780_DATAPORT, HD44780_DATABIT4);
	} else {
		GPIO_ResetBits( HD44780_DATAPORT, HD44780_DATABIT4);
	}
	if (data & 0x20) {
		GPIO_SetBits( HD44780_DATAPORT, HD44780_DATABIT5);
	} else {
		GPIO_ResetBits( HD44780_DATAPORT, HD44780_DATABIT5);
	}
	if (data & 0x40) {
		GPIO_SetBits( HD44780_DATAPORT, HD44780_DATABIT6);
	} else {
		GPIO_ResetBits( HD44780_DATAPORT, HD44780_DATABIT6);
	}
	if (data & 0x80) {
		GPIO_SetBits( HD44780_DATAPORT, HD44780_DATABIT7);
	} else {
		GPIO_ResetBits( HD44780_DATAPORT, HD44780_DATABIT7);
	}

	/* set the EN signal */
	hd44780_EN_On();

	/* wait */
	hd44780_EN_high_delay()
	;

	/* reset the EN signal */
	hd44780_EN_Off();
}

#if HD44780_CONF_BUS == HD44780_FUNC_BUS_4BIT

void hd44780_wr_lo_nibble(unsigned char data) {
	if (data & 0x01) {
		GPIO_SetBits( HD44780_DATAPORT, HD44780_DATABIT4);
	} else {
		GPIO_ResetBits( HD44780_DATAPORT, HD44780_DATABIT4);
	}
	if (data & 0x02) {
		GPIO_SetBits( HD44780_DATAPORT, HD44780_DATABIT5);
	} else {
		GPIO_ResetBits( HD44780_DATAPORT, HD44780_DATABIT5);
	}
	if (data & 0x04) {
		GPIO_SetBits( HD44780_DATAPORT, HD44780_DATABIT6);
	} else {
		GPIO_ResetBits( HD44780_DATAPORT, HD44780_DATABIT6);
	}
	if (data & 0x08) {
		GPIO_SetBits( HD44780_DATAPORT, HD44780_DATABIT7);
	} else {
		GPIO_ResetBits( HD44780_DATAPORT, HD44780_DATABIT7);
	}

	/* set the EN signal */
	hd44780_EN_On();

	/* wait */
	hd44780_EN_high_delay()
	;

	/* reset the EN signal */
	hd44780_EN_Off();
}

/* 4bit bus version */
void hd44780_write(unsigned char data) {
	/* send the data bits - high nibble first */
	hd44780_wr_hi_nibble(data);
	hd44780_wr_lo_nibble(data);
}
#endif /* HD44780_CONF_BUS == HD44780_FUNC_BUS_4BIT */

#if HD44780_CONF_BUS == HD44780_FUNC_BUS_8BIT

/* 8bit bus version */
void hd44780_write( unsigned char data )
{
	/* set the data bits */
	if ( data & 0x01 ) {
		GPIO_SetBits( HD44780_DATAPORT, HD44780_DATABIT0 );
	} else {
		GPIO_ResetBits( HD44780_DATAPORT, HD44780_DATABIT0 );
	}
	if ( data & 0x02 ) {
		GPIO_SetBits( HD44780_DATAPORT, HD44780_DATABIT1 );
	} else {
		GPIO_ResetBits( HD44780_DATAPORT, HD44780_DATABIT1 );
	}
	if ( data & 0x04 ) {
		GPIO_SetBits( HD44780_DATAPORT, HD44780_DATABIT2 );
	} else {
		GPIO_ResetBits( HD44780_DATAPORT, HD44780_DATABIT2 );
	}
	if ( data & 0x08 ) {
		GPIO_SetBits( HD44780_DATAPORT, HD44780_DATABIT3 );
	} else {
		GPIO_ResetBits( HD44780_DATAPORT, HD44780_DATABIT3 );
	}
	if ( data & 0x10 ) {
		GPIO_SetBits( HD44780_DATAPORT, HD44780_DATABIT4 );
	} else {
		GPIO_ResetBits( HD44780_DATAPORT, HD44780_DATABIT4 );
	}
	if ( data & 0x20 ) {
		GPIO_SetBits( HD44780_DATAPORT, HD44780_DATABIT5 );
	} else {
		GPIO_ResetBits( HD44780_DATAPORT, HD44780_DATABIT5 );
	}
	if ( data & 0x40 ) {
		GPIO_SetBits( HD44780_DATAPORT, HD44780_DATABIT6 );
	} else {
		GPIO_ResetBits( HD44780_DATAPORT, HD44780_DATABIT6 );
	}
	if ( data & 0x80 ) {
		GPIO_SetBits( HD44780_DATAPORT, HD44780_DATABIT7 );
	} else {
		GPIO_ResetBits( HD44780_DATAPORT, HD44780_DATABIT7 );
	}

	/* tell the lcd that we have a command to read in */
	hd44780_EN_On();

	/* wait long enough so that the lcd can see the command */
	hd44780_EN_high_delay();

	/* reset the ce line */
	hd44780_EN_Off();
	hd44780_init_end_delay();

}
#endif /* HD44780_CONF_BUS == HD44780_FUNC_BUS_8BIT */

void hd44780_wr_cmd(unsigned char cmd) {
	hd44780_RS_Off();
	hd44780_write(cmd);
}

void hd44780_wr_data(unsigned char data) {
	hd44780_RS_On();
	hd44780_write(data);
}
/********************************************************************************************/

/*********************************************************************************************
 Function name   : hd44780_Delay
 Author 					: Grant Phillips
 Date Modified   : 25/08/2013
 Compiler        : Keil ARM-MDK (uVision V4.70.0.0)

 Description			: Creates a delay which is simply a code loop which is independent from any
 hardware timers.

 Special Note(s) : NONE

 Parameters			: del		-	32-bit value to represent the delay cycles
 Return value		: NONE
 *********************************************************************************************/
void hd44780_Delay(unsigned long del) {
// I don't like using loops for timing, so I just set a longish hal delay to ensure it works
//	unsigned long i = 0;

//	while (i < del)
//		i++;
	HAL_Delay(10);
}

/*********************************************************************************************
 Function name   : HD44780_Init
 Author 					: Grant Phillips
 Date Modified   : 16/10/2013
 Compiler        : Keil ARM-MDK (uVision V4.70.0.0)

 Description			: Initializes the HD44780 lcd module

 Special Note(s) : NONE

 Parameters			: NONE
 Return value		: NONE
 *********************************************************************************************/
void HD44780_Init(void) {
	GPIO_InitTypeDef GPIO_InitStructure;

	/* Configure the peripheral clocks for the HD44780 data and control lines */
	//RCC_AHBPeriphClockCmd(HD44780_RCC_AHBPeriph, ENABLE);
	__GPIOB_CLK_ENABLE()
	;

	/* Configure the HD44780 Data lines (DB7 - DB4) as outputs*/
	GPIO_InitStructure.Pin = HD44780_DATABIT7 | HD44780_DATABIT6
			| HD44780_DATABIT5 | HD44780_DATABIT4;
	GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStructure.Pull = GPIO_PULLUP;
	GPIO_InitStructure.Speed = GPIO_SPEED_HIGH;

	HAL_GPIO_Init(HD44780_DATAPORT, &GPIO_InitStructure);

	/* Configure the HD44780 Control lines (RS, RW, EN) as outputs*/
	/* removed HD44780_RW_BIT from this declaration as we don't use
	 * R/~W on the LCD is grounded.
	 */
	GPIO_InitStructure.Pin = HD44780_RS_BIT |HD44780_RW_BIT| HD44780_EN_BIT;
	GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStructure.Pull = GPIO_PULLUP;
	GPIO_InitStructure.Speed = GPIO_SPEED_HIGH;

	HAL_GPIO_Init(HD44780_CONTROLPORT, &GPIO_InitStructure);

	/* clear control bits */
	hd44780_EN_Off();
	hd44780_RS_Off();
	hd44780_RW_Off();

	/* wait initial delay for LCD to settle */
	//HAL_Delay(100);		//added as nothing here and spec'd as 100ms after power-on. R. Hofer
	/* reset procedure - 3 function calls resets the device */
	hd44780_init_delay();
	hd44780_wr_hi_nibble( HD44780_CMD_RESET);
	hd44780_init_delay2();
	hd44780_wr_hi_nibble( HD44780_CMD_RESET);
	hd44780_init_delay3();
	hd44780_wr_hi_nibble( HD44780_CMD_RESET);

#if HD44780_CONF_BUS == HD44780_FUNC_BUS_4BIT
	/* 4bit interface */
	hd44780_wr_hi_nibble( HD44780_CMD_FUNCTION);
#endif /* HD44780_CONF_BUS == HD44780_FUNC_BUS_4BIT */

	/* sets the configured values - can be set again only after reset */
	hd44780_function(HD44780_CONF_BUS, HD44780_CONF_LINES, HD44780_CONF_FONT);

	/* turn the display on with no cursor or blinking */
	hd44780_display(HD44780_DISP_ON, HD44780_DISP_CURS_OFF,
			HD44780_DISP_BLINK_OFF);

	/* clear the display */
	hd44780_clear();

	/* addr increment, shift cursor */
	hd44780_entry(HD44780_ENTRY_ADDR_INC, HD44780_ENTRY_SHIFT_CURS);

}

/*********************************************************************************************
 Function name   : HD44780_PutChar
 Author 		 : Grant Phillips
 Date Modified   : 16/10/2013
 Compiler        : Keil ARM-MDK (uVision V4.70.0.0)

 Description			: Prints a character at the current character cursor position

 Special Note(s) : NONE

 Parameters			: c				-	character to print

 Return value		: NONE
 *********************************************************************************************/
void HD44780_PutChar(unsigned char c) {
	hd44780_wr_data(c & 0xff);
}

/*********************************************************************************************
 Function name   : HD44780_GotoXY
 Author 					: Grant Phillips
 Date Modified   : 16/10/2013
 Compiler        : Keil ARM-MDK (uVision V4.70.0.0)

 Description			: Changes the position of the current character cursor from where the next
 characters will be printed.

 Special Note(s) : NONE

 Parameters			: x				-	column position (0 - HD44780_DISP_LENGTH-1)
 y				-	row position (0 - HD44780_DISP_ROWS-1)

 Return value		: NONE
 *********************************************************************************************/
void HD44780_GotoXY(unsigned char x, unsigned char y) {
	unsigned char copy_y = 0;

	if (x > (HD44780_DISP_LENGTH - 1))
		x = 0;

	if (y > (HD44780_DISP_ROWS - 1))
		y = 0;

	switch (y) {
	case 0:
		copy_y = 0x80;
		break;
	case 1:
		copy_y = 0xc0;
		break;
	case 2:
		copy_y = 0x94;
		break;
	case 3:
		copy_y = 0xd4;
		break;
	}
	hd44780_wr_cmd(x + copy_y);
}

/*********************************************************************************************
 Function name   : HD44780_PutStr
 Author 					: Grant Phillips
 Date Modified   : 16/10/2013
 Compiler        : Keil ARM-MDK (uVision V4.70.0.0)

 Description			: Prints a string at the current character cursor position.

 Special Note(s) : NONE

 Parameters			: str			-	string (char array) to print

 Return value		: NONE
 *********************************************************************************************/
void HD44780_PutStr(char *str) {
	__IO unsigned int i = 0;

	do {
		HD44780_PutChar(str[i]);
		i++;
	} while (str[i] != '\0');
}

/*********************************************************************************************
 Function name   : HD44780_ClrScr
 Author 					: Grant Phillips
 Date Modified   : 16/10/2013
 Compiler        : Keil ARM-MDK (uVision V4.70.0.0)

 Description			: Clears the display

 Special Note(s) : NONE

 Parameters			: NONE
 Return value		: NONE
 *********************************************************************************************/
void HD44780_ClrScr(void) {
	hd44780_wr_cmd(HD44780_CMD_CLEAR);
}



//User Code made by Yunseok Myung
////////////////////////////////////////////////////////////////////////////////
// FUNCTION      : HD44780_PutStr_Align
// DESCRIPTION   :
//	- add align function to the function named HD44780_PutStr
//
// PARAMETERS    :
//	- str -> string (char array) to print
//	- lineY -> select which Y line (0: 1st line, 1: 2nd line)
//	- op -> select align (3 options : LEFT, RIGHT, CENTER)
//
// RETURNS       :
//	- N/A
////////////////////////////////////////////////////////////////////////////////

void HD44780_PutStr_Align(char *str, char lineY, char op) {
	if(op == LEFT)	//left align
	{
		HD44780_GotoXY(0,lineY);
		HD44780_PutStr(str);
	}
	else if (op == CENTER || op == RIGHT)	//center or right
	{
		int i=0;
		while(1)
		{
			if (!str[++i])	//count number of str
				break;
		}
		if (op == CENTER)	//center
		{
			HD44780_GotoXY((unsigned char)((HD44780_DISP_LENGTH / 2) - (int)(i/2)), lineY);	//decide starting index
			HD44780_PutStr(str);
		}
		else	//right
		{
			HD44780_GotoXY((unsigned char)(HD44780_DISP_LENGTH - i), lineY);	//decide starting index
			HD44780_PutStr(str);
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
// FUNCTION      : HD44780_ClrPoint
// DESCRIPTION   :
//	- clear LCD areas from a specific point
//
// PARAMETERS    :
//	- x -> x point
//	- y -> y point
//	- num -> how many areas which want to remove
//
// RETURNS       :
//	- N/A
////////////////////////////////////////////////////////////////////////////////

void HD44780_ClrPoint(unsigned char x, unsigned char y, char num)
{
	for(int i=0; i<num; i++)
	{
		HD44780_GotoXY(x+i, y);
		hd44780_wr_data(0x20);
	}
}

////////////////////////////////////////////////////////////////////////////////
// FUNCTION      : HD44780_Set_Emoji
// DESCRIPTION   :
//	- set and draw emogi based on temperature range
//
// PARAMETERS    :
//	- op -> flag which express current temperature range.
//
// RETURNS       :
//	- N/A
////////////////////////////////////////////////////////////////////////////////

void HD44780_Set_Emoji(uint8_t op)
{

	switch(op)
	{
		case 1:
			HD44780_Emogi_Death();
			break;
		case 2:
			HD44780_Emogi_Winter();
			break;
		case 3:
			HD44780_Emogi_HappyFace();
			break;
		case 4:
			HD44780_Emogi_Summer();
			break;
		case 5:
			HD44780_Emogi_Buring();
			break;
	}
	HD44780_Draw_Emoji();
}

////////////////////////////////////////////////////////////////////////////////
// FUNCTION      : HD44780_Draw_Emoji
// DESCRIPTION   :
//	- draw emogi in specific areas on LCD
//
// PARAMETERS    :
//	- N/A
//
// RETURNS       :
//	- N/A
////////////////////////////////////////////////////////////////////////////////

void HD44780_Draw_Emoji()
{
	const int offset = 12;

	HD44780_GotoXY(offset + 0, 0);
	hd44780_wr_data(0x00);

	HD44780_GotoXY(offset + 1, 0);
	hd44780_wr_data(0x01);

	HD44780_GotoXY(offset + 2, 0);
	hd44780_wr_data(0x02);

	HD44780_GotoXY(offset + 3, 0);
	hd44780_wr_data(0x03);

	HD44780_GotoXY(offset + 0, 1);
	hd44780_wr_data(0x04);

	HD44780_GotoXY(offset + 1, 1);
	hd44780_wr_data(0x05);

	HD44780_GotoXY(offset + 2, 1);
	hd44780_wr_data(0x06);

	HD44780_GotoXY(offset + 3, 1);
	hd44780_wr_data(0x07);
}

////////////////////////////////////////////////////////////////////////////////
// FUNCTION      : HD44780_Emogi_HappyFace
// FUNCTION      : HD44780_Emogi_Summer
// FUNCTION      : HD44780_Emogi_Death
// FUNCTION      : HD44780_Emogi_Winter
// FUNCTION      : HD44780_Emogi_Buring
// DESCRIPTION   :
//	- making custom font to the CGRAM in LCD
//
// PARAMETERS    :
//	- N/A
//
// RETURNS       :
//	- N/A
////////////////////////////////////////////////////////////////////////////////

void HD44780_Emogi_HappyFace()
{

	char cusEmoji[8][8] = {	{0x03, 0x06, 0x0C, 0x18, 0x10, 0x10, 0x10, 0x10},
							{0x1F, 0x00, 0x00, 0x00, 0x04, 0x0A, 0x11, 0x11},
							{0x1F, 0x00, 0x00, 0x00, 0x04, 0x0A, 0x11, 0x11},
							{0x18, 0x0C, 0x06, 0x03, 0x01, 0x01, 0x01, 0x01},
							{0x10, 0x10, 0x10, 0x10, 0x18, 0x0C, 0x06, 0x03},
							{0x00, 0x00, 0x08, 0x04, 0x03, 0x00, 0x00, 0x1F},
							{0x00, 0x00, 0x02, 0x04, 0x18, 0x00, 0x00, 0x1F},
							{0x01, 0x01, 0x01, 0x01, 0x03, 0x06, 0x0C, 0x18} };

	for(int i=0; i<8; i++)
	{
		hd44780_wr_cmd(0x40+(i*8));
		for(int j=0; j<8; j++)
			hd44780_wr_data(cusEmoji[i][j]);
	}

}


void HD44780_Emogi_Summer()
{

	char cusEmoji[8][8] = {	{0x03, 0x06, 0x0C, 0x18, 0x10, 0x10, 0x10, 0x10},
							{0x1F, 0x00, 0x00, 0x00, 0x04, 0x0A, 0x11, 0x11},
							{0x1F, 0x00, 0x00, 0x00, 0x04, 0x0A, 0x11, 0x11},
							{0x04, 0x0A, 0x1b, 0x11, 0x11, 0x11, 0x0e, 0x00},
							{0x10, 0x10, 0x10, 0x10, 0x18, 0x0C, 0x06, 0x03},
							{0x00, 0x00, 0x08, 0x04, 0x03, 0x00, 0x00, 0x1F},
							{0x00, 0x00, 0x02, 0x04, 0x18, 0x00, 0x00, 0x1F},
							{0x01, 0x01, 0x01, 0x01, 0x03, 0x06, 0x0C, 0x18} };

	for(int i=0; i<8; i++)
	{
		hd44780_wr_cmd(0x40+(i*8));
		for(int j=0; j<8; j++)
			hd44780_wr_data(cusEmoji[i][j]);
	}

}

void HD44780_Emogi_Death()
{

	char cusEmoji[8][8] = {	{0x03, 0x06, 0x0C, 0x18, 0x10, 0x10, 0x10, 0x10},
							{0x1F, 0x00, 0x00, 0x11, 0x0A, 0x04, 0x0A, 0x11},	//x
							{0x1F, 0x00, 0x00, 0x11, 0x0A, 0x04, 0x0A, 0x11},	//x
							{0x18, 0x0C, 0x06, 0x03, 0x01, 0x01, 0x01, 0x01},
							{0x10, 0x10, 0x10, 0x10, 0x18, 0x0C, 0x06, 0x03},
							{0x00, 0x00, 0x00, 0x0F, 0x00, 0x00, 0x00, 0x1F},
							{0x00, 0x00, 0x00, 0x1E, 0x00, 0x00, 0x00, 0x1F},
							{0x01, 0x01, 0x01, 0x01, 0x03, 0x06, 0x0C, 0x18} };

	for(int i=0; i<8; i++)
	{
		hd44780_wr_cmd(0x40+(i*8));
		for(int j=0; j<8; j++)
			hd44780_wr_data(cusEmoji[i][j]);
	}

}

void HD44780_Emogi_Winter()
{

	char cusEmoji[8][8] = {	{0x00, 0x04, 0x11, 0x04, 0x11, 0x04, 0x10, 0x10},
							{0x1F, 0x00, 0x00, 0x00, 0x04, 0x0A, 0x11, 0x11},
							{0x1F, 0x00, 0x00, 0x00, 0x04, 0x0A, 0x11, 0x11},
							{0x18, 0x0C, 0x00, 0x04, 0x11, 0x04, 0x11, 0x04},
							{0x10, 0x10, 0x10, 0x10, 0x18, 0x0C, 0x06, 0x03},
							{0x00, 0x00, 0x07, 0x08, 0x07, 0x00, 0x00, 0x1F},
							{0x00, 0x00, 0x1C, 0x02, 0x1C, 0x00, 0x00, 0x1F},
							{0x01, 0x01, 0x01, 0x01, 0x03, 0x06, 0x0C, 0x18} };

	for(int i=0; i<8; i++)
	{
		hd44780_wr_cmd(0x40+(i*8));
		for(int j=0; j<8; j++)
			hd44780_wr_data(cusEmoji[i][j]);
	}

}

void HD44780_Emogi_Buring()
{

	char cusEmoji[8][8] = {	{0x03, 0x06, 0x0C, 0x18, 0x10, 0x10, 0x10, 0x10},
							{0x1F, 0x00, 0x00, 0x00, 0x04, 0x0A, 0x11, 0x11},
							{0x1F, 0x00, 0x00, 0x00, 0x04, 0x0A, 0x11, 0x11},
							{0x04, 0x0A, 0x1b, 0x11, 0x11, 0x11, 0x0e, 0x00},
							{0x04, 0x0A, 0x1b, 0x11, 0x11, 0x11, 0x0e, 0x00},
							{0x00, 0x00, 0x08, 0x04, 0x03, 0x00, 0x00, 0x1F},
							{0x00, 0x00, 0x02, 0x04, 0x18, 0x00, 0x00, 0x1F},
							{0x01, 0x01, 0x01, 0x01, 0x03, 0x06, 0x0C, 0x18} };
	for(int i=0; i<8; i++)
	{
		hd44780_wr_cmd(0x40+(i*8));
		for(int j=0; j<8; j++)
			hd44780_wr_data(cusEmoji[i][j]);
	}
}

