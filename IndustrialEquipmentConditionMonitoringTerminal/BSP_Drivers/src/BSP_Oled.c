#include "BSP_OledFont.h"
#include "BSP_Oled.h"
#include "stm32f4xx_hal.h"

extern I2C_HandleTypeDef hi2c1;

//初始化命令
uint8_t CMD_Data[]={
0xAE, 0x00, 0x10, 0x40, 0xB0, 0x81, 0xFF, 0xA1, 0xA6, 0xA8, 0x3F,

0xC8, 0xD3, 0x00, 0xD5, 0x80, 0xD8, 0x05, 0xD9, 0xF1, 0xDA, 0x12,

0xD8, 0x30, 0x8D, 0x14, 0xAF};

void BSP_OLED_WriteInitCommands()
{
	uint8_t i = 0;
	for(i = 0; i < 27; i++){
		HAL_I2C_Mem_Write(&hi2c1, 0x78, 0x00, I2C_MEMADD_SIZE_8BIT, CMD_Data+i, 1, 0x100);
	}
}

//向设备写控制命令
void BSP_OLED_WriteCommand(uint8_t cmd)
{
	HAL_I2C_Mem_Write(&hi2c1, 0x78, 0x00, I2C_MEMADD_SIZE_8BIT, &cmd, 1, 0x100);
}

//向设备写数据
void BSP_OLED_WriteData(uint8_t data)
{
	HAL_I2C_Mem_Write(&hi2c1, 0x78, 0x40, I2C_MEMADD_SIZE_8BIT, &data, 1, 0x100);
}

//初始化oled屏幕
void BSP_OLED_Init(void)
{
	HAL_Delay(200);
	BSP_OLED_WriteInitCommands();
}

//清屏size12 size16要清两行，其他函数有类似情况
void BSP_OLED_Clear()
{
	uint8_t i, n;
	for(i = 0; i < 8; i++)
	{
		BSP_OLED_WriteCommand(0xb0 + i);
		BSP_OLED_WriteCommand (0x00);
		BSP_OLED_WriteCommand (0x10);
		for(n = 0; n < 128; n++)
			BSP_OLED_WriteData(0);
	}
}

//清行
void BSP_OLED_ClearRow(uint8_t i)
{
	uint8_t n;
	BSP_OLED_WriteCommand(0xb0 + i);
	BSP_OLED_WriteCommand (0x00);
	BSP_OLED_WriteCommand (0x10);
	for(n = 0; n < 128; n++)
		BSP_OLED_WriteData(0);
}

//开启OLED显示
void BSP_OLED_DisplayOn(void)
{
	BSP_OLED_WriteCommand(0X8D);  //SET DCDC命令
	BSP_OLED_WriteCommand(0X14);  //DCDC ON
	BSP_OLED_WriteCommand(0XAF);  //DISPLAY ON
}

//关闭OLED显示
void BSP_OLED_DisplayOff(void)
{
	BSP_OLED_WriteCommand(0X8D);  //SET DCDC命令
	BSP_OLED_WriteCommand(0X10);  //DCDC OFF
	BSP_OLED_WriteCommand(0XAE);  //DISPLAY OFF
}




void BSP_OLED_SetContrast()
{
	BSP_OLED_WriteCommand(0X81);
	BSP_OLED_WriteCommand(0xf5);
}




void BSP_OLED_SetPosition(uint8_t x, uint8_t y)
{
	BSP_OLED_WriteCommand(0xb0 + y);
	BSP_OLED_WriteCommand(((x & 0xf0) >> 4) | 0x10);
	BSP_OLED_WriteCommand(x & 0x0f);
}

void BSP_OLED_Fill(void)
{
	uint8_t i, n;
	for(i = 0; i < 8; i++)
	{
		BSP_OLED_WriteCommand(0xb0 + i);    //设置页地址（0~7）
		BSP_OLED_WriteCommand(0x00);      //设置显示位置—列低地址
		BSP_OLED_WriteCommand(0x10);      //设置显示位置—列高地址
		for(n = 0; n < 128; n++)
			BSP_OLED_WriteData(1);
	} //更新显示
}

unsigned int BSP_OLED_Pow(uint8_t m, uint8_t n)
{
	unsigned int result = 1;
	while(n--)result *= m;
	return result;
}

//在指定位置显示一个字符,包括部分字符
//x:0~127
//y:0~63
//mode:0,反白显示;1,正常显示
//size:选择字体 40/32/16/12
void BSP_OLED_ShowChar(uint8_t x, uint8_t y, uint8_t chr, uint8_t Char_Size)
{
    unsigned char c = 0, i = 0;
    
    c = chr - ' ';//得到偏移后的值
    if(x > 128 - 1)
    {
        x = 0;
        y = y + 2;
    }
	
	if (Char_Size == 64)
	{
		c = chr - '0';
		BSP_OLED_SetPosition(x, y);
		for (i = 0; i < 32; i++)
			BSP_OLED_WriteData(F32X64[c * 256 + i]);
		
		BSP_OLED_SetPosition(x, y + 1);
		for (i = 0; i < 32; i++)
			BSP_OLED_WriteData(F32X64[c * 256 + i + 32]);
		
		BSP_OLED_SetPosition(x, y + 2);
		for (i = 0; i < 32; i++)
			BSP_OLED_WriteData(F32X64[c * 256 + i + 64]);
		
		BSP_OLED_SetPosition(x, y + 3);
		for (i = 0; i < 32; i++)
			BSP_OLED_WriteData(F32X64[c * 256 + i + 96]);
		
		BSP_OLED_SetPosition(x, y + 4);
		for (i = 0; i < 32; i++)
			BSP_OLED_WriteData(F32X64[c * 256 + i + 128]);
		
		BSP_OLED_SetPosition(x, y + 5);
		for (i = 0; i < 32; i++)
			BSP_OLED_WriteData(F32X64[c * 256 + i + 160]);
			
		BSP_OLED_SetPosition(x, y + 6);
		for (i = 0; i < 32; i++)
			BSP_OLED_WriteData(F32X64[c * 256 + i + 192]);
			
		BSP_OLED_SetPosition(x, y + 7);
		for (i = 0; i < 32; i++)
			BSP_OLED_WriteData(F32X64[c * 256 + i + 224]);
	}
    else if (Char_Size == 40)
    {
        BSP_OLED_SetPosition(x, y);
        for (i = 0; i < 20; i++)
            BSP_OLED_WriteData(F20X40[c * 100 + i]); 
        
        BSP_OLED_SetPosition(x, y + 1);
        for (i = 0; i < 20; i++)
            BSP_OLED_WriteData(F20X40[c * 100 + i + 20]); 
        
        BSP_OLED_SetPosition(x, y + 2);
        for (i = 0; i < 20; i++)
            BSP_OLED_WriteData(F20X40[c * 100 + i + 40]);
        
        BSP_OLED_SetPosition(x, y + 3);
        for (i = 0; i < 20; i++)
            BSP_OLED_WriteData(F20X40[c * 100 + i + 60]);
        
        BSP_OLED_SetPosition(x, y + 4);
        for (i = 0; i < 20; i++)
            BSP_OLED_WriteData(F20X40[c * 100 + i + 80]);
    }
    else if (Char_Size == 32)
    {
        BSP_OLED_SetPosition(x, y);
        for (i = 0; i < 16; i++)
            BSP_OLED_WriteData(F16X32[c * 64 + i]);  
        
        BSP_OLED_SetPosition(x, y + 1);
        for (i = 0; i < 16; i++)
            BSP_OLED_WriteData(F16X32[c * 64 + i + 16]); 
        
        BSP_OLED_SetPosition(x, y + 2);
        for (i = 0; i < 16; i++)
            BSP_OLED_WriteData(F16X32[c * 64 + i + 32]);
        
        BSP_OLED_SetPosition(x, y + 3);
        for (i = 0; i < 16; i++)
            BSP_OLED_WriteData(F16X32[c * 64 + i + 48]);
    }
    else if(Char_Size == 16)
    {
        BSP_OLED_SetPosition(x,y);
        for(i=0;i<8;i++)
            BSP_OLED_WriteData(F8x16[c * 16 + i]);
        
        BSP_OLED_SetPosition(x, y + 1);
        for(i = 0; i < 8;i++)
            BSP_OLED_WriteData(F8x16[c*16+i+8]);
    }
    else 
    {
        BSP_OLED_SetPosition(x, y);
        
        for(i = 0; i < 6; i++)
            BSP_OLED_WriteData(F6x8[c][i]);

    }
}

 //显示2个数字
//x,y :起点坐标
//len :数字的位数
//size:字体大小
//mode:模式	0,填充模式;1,叠加模式
//num:数值(0~4294967295);
void BSP_OLED_ShowNumber(uint8_t x,uint8_t y,unsigned int num,uint8_t len,uint8_t size2)
{
	uint8_t t, temp;
	uint8_t enshow = 0;
	for(t = 0; t < len; t++)
	{
		temp = (num / BSP_OLED_Pow(10, len - t - 1)) % 10;
		if(enshow == 0 && t < (len - 1))
		{
			if(temp == 0)
			{
				BSP_OLED_ShowChar(x + (size2 / 2) * t, y, ' ', size2);
				continue;
			}
			else 
				enshow=1;
		}
	 	BSP_OLED_ShowChar(x + (size2 / 2) * t, y, temp + '0', size2);
	}
}

//显示一个字符号串
void BSP_OLED_ShowString(uint8_t x, uint8_t y, const uint8_t *chr, uint8_t Char_Size)
{
	unsigned char j = 0;
	while (chr[j] != '\0')
	{		
		BSP_OLED_ShowChar(x, y, chr[j], Char_Size);
		x += 8;
		if(x > 120)
		{
			x = 0;
			y += 2;
		}
		j++;
	}
}

// Hzk entries 6..10 (WIFI:) use 8 columns per page, Chinese uses 16.
static uint8_t OLED_GlyphWidth(uint8_t index)
{
    return (index >= 6 && index <= 10) ? 8 : 16;
}

void BSP_OLED_ShowChinese(uint8_t x, uint8_t y, uint8_t no)
{
    uint8_t width = OLED_GlyphWidth(no);
    for (uint8_t page = 0; page < 2; page++)
    {
        BSP_OLED_SetPosition(x, y + page);
        for (uint8_t col = 0; col < width; col++)
        {
            BSP_OLED_WriteData(Hzk[2 * no + page][col]);
        }
    }
}

void BSP_OLED_DrawBitmap(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, const uint8_t *pic)
{
    uint8_t temp_page = 0;
    uint8_t start_page = y0 / 8;
    uint8_t end_page = y1 / 8;
    for (temp_page = start_page; temp_page < end_page; temp_page++)
    {
		BSP_OLED_SetPosition(x0, temp_page);
		for(int t = 0; t < 128; t++)
		{
			BSP_OLED_WriteData(*(pic++));
		}
		x0 = 0;
    }
}

void BSP_OLED_TestChinese(void)
{
    // Hzk 字模索引，每个字模占两页。
    static const uint8_t lines[4][7] = {
        {2, 3, 10, 11, 12},  // 转速:正常
        {6, 7, 8, 9, 10, 13, 12},  // WIFI:异常
        {14, 15, 10, 16, 17},      // 振动:过高
        {4, 5, 10, 18, 19}         // 温度:过低
    };
    static const uint8_t lengths[] = {5, 7, 5, 5};

    BSP_OLED_Clear();
    for (uint8_t row = 0; row < 4; row++)
    {
        uint8_t x = 0;
        for (uint8_t col = 0; col < lengths[row]; col++)
        {
            BSP_OLED_ShowChinese(x, row * 2, lines[row][col]);
            x += OLED_GlyphWidth(lines[row][col]);
        }
    }
}
