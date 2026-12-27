#ifndef BSP_OLED_H
#define BSP_OLED_H

#include <stdint.h>
#include "stm32f4xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/** 初始化 OLED 屏幕并发送控制器配置命令。 */
void BSP_OLED_Init(void);

/** 清空整个屏幕。 */
void BSP_OLED_Clear(void);

/** 清空指定页（有效范围：0~7）。 */
void BSP_OLED_ClearRow(uint8_t page);

/** 打开屏幕电源并启用显示输出。 */
void BSP_OLED_DisplayOn(void);

/** 关闭屏幕电源并停止显示输出。 */
void BSP_OLED_DisplayOff(void);

/** 设置显示对比度（当前驱动使用固定值）。 */
void BSP_OLED_SetContrast(void);

/** 设置绘制起点；x 为列（0~127），page 为页（0~7）。 */
void BSP_OLED_SetPosition(uint8_t x, uint8_t page);

/** 将整个屏幕填充为亮点。 */
void BSP_OLED_Fill(void);

/** 在指定位置显示字符；字体大小支持 12、16、32、40、64。 */
void BSP_OLED_ShowChar(uint8_t x, uint8_t page, uint8_t character, uint8_t fontSize);

/** 按指定位数显示无符号整数，前导零以空格显示。 */
void BSP_OLED_ShowNumber(uint8_t x, uint8_t page, unsigned int number,
                         uint8_t digits, uint8_t fontSize);

/** 从指定位置显示以空字符结尾的字符串。 */
void BSP_OLED_ShowString(uint8_t x, uint8_t page, const uint8_t *text,
                         uint8_t fontSize);

/** 按索引显示字模，6～10 为 8×16 的 WIFI:，其余为 16×16 汉字。 */
void BSP_OLED_ShowChinese(uint8_t x, uint8_t page, uint8_t index);

/** OLED 初始化后调用，清屏并显示四行字模测试文本。 */
void BSP_OLED_TestChinese(void);

/** 按页面数据绘制位图；图片数据按页排列。 */
void BSP_OLED_DrawBitmap(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1,
                         const uint8_t *bitmap);

#ifdef __cplusplus
}
#endif

#endif /* BSP_OLED_H */
