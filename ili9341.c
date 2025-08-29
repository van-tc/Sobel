/* Includes ------------------------------------------------------------------*/
#include "ili9341.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/
static void ILI9341_WriteCommand(uint8_t cmd);
static void ILI9341_WriteData(uint8_t data);
static void ILI9341_WriteData16(uint16_t data);
static void ILI9341_Reset(void);

/* Private functions --------------------------------------------------------*/

/**
  * @brief  Write command to ILI9341
  * @param  cmd: Command byte
  * @retval None
  */
static void ILI9341_WriteCommand(uint8_t cmd)
{
    /* Set DC pin low for command */
    gpio_bits_reset(DISPLAY_PORT, DISPLAY_DC_PIN);
    
    /* Set CS pin low to select display */
    gpio_bits_reset(DISPLAY_PORT, DISPLAY_CS_PIN);
    
    /* Send command via SPI2 */
    while(!spi_i2s_flag_get(SPI2, SPI_I2S_TDBE_FLAG));
    spi_i2s_data_transmit(SPI2, cmd);
    
    /* Wait for transmission complete */
    while(!spi_i2s_flag_get(SPI2, SPI_I2S_BF_FLAG));
    
    /* Set CS pin high to deselect display */
    gpio_bits_set(DISPLAY_PORT, DISPLAY_CS_PIN);
}

/**
  * @brief  Write data to ILI9341
  * @param  data: Data byte
  * @retval None
  */
static void ILI9341_WriteData(uint8_t data)
{
    /* Set DC pin high for data */
    gpio_bits_set(DISPLAY_PORT, DISPLAY_DC_PIN);
    
    /* Set CS pin low to select display */
    gpio_bits_reset(DISPLAY_PORT, DISPLAY_CS_PIN);
    
    /* Send data via SPI2 */
    while(!spi_i2s_flag_get(SPI2, SPI_I2S_TDBE_FLAG));
    spi_i2s_data_transmit(SPI2, data);
    
    /* Wait for transmission complete */
    while(!spi_i2s_flag_get(SPI2, SPI_I2S_BF_FLAG));
    
    /* Set CS pin high to deselect display */
    gpio_bits_set(DISPLAY_PORT, DISPLAY_CS_PIN);
}

/**
  * @brief  Write 16-bit data to ILI9341
  * @param  data: 16-bit data
  * @retval None
  */
static void ILI9341_WriteData16(uint16_t data)
{
    ILI9341_WriteData((data >> 8) & 0xFF);
    ILI9341_WriteData(data & 0xFF);
}

/**
  * @brief  Reset ILI9341 display
  * @param  None
  * @retval None
  */
static void ILI9341_Reset(void)
{
    /* Reset sequence */
    gpio_bits_reset(DISPLAY_PORT, DISPLAY_RST_PIN);
    
    /* Wait for reset */
    for(volatile uint32_t i = 0; i < 100000; i++);
    
    gpio_bits_set(DISPLAY_PORT, DISPLAY_RST_PIN);
    
    /* Wait for reset complete */
    for(volatile uint32_t i = 0; i < 100000; i++);
}

/**
  * @brief  Initialize ILI9341 display
  * @param  None
  * @retval None
  */
void ILI9341_Init(void)
{
    /* Reset display */
    ILI9341_Reset();
    
    /* Wait longer after reset */
    for(volatile uint32_t i = 0; i < 500000; i++);
    
    /* Software reset */
    ILI9341_WriteCommand(ILI9341_SWRESET);
    
    /* Wait for reset */
    for(volatile uint32_t i = 0; i < 500000; i++);
    
    /* Exit sleep mode */
    ILI9341_WriteCommand(ILI9341_SLPOUT);
    
    /* Wait for sleep out */
    for(volatile uint32_t i = 0; i < 500000; i++);
    
    /* Set pixel format to 16-bit per pixel */
    ILI9341_WriteCommand(ILI9341_PIXFMT);
    ILI9341_WriteData(0x55);  // 16-bit/pixel
    
    /* Set memory access control - try different orientation */
    ILI9341_WriteCommand(ILI9341_MADCTL);
    ILI9341_WriteData(0x48);  // Row/Column order, BGR color filter
    
    /* Set display function control */
    ILI9341_WriteCommand(0xB6);
    ILI9341_WriteData(0x08);
    ILI9341_WriteData(0x82);
    ILI9341_WriteData(0x27);
    
    /* Set power control 1 */
    ILI9341_WriteCommand(0xC0);
    ILI9341_WriteData(0x0E);
    ILI9341_WriteData(0x00);
    
    /* Set power control 2 */
    ILI9341_WriteCommand(0xC1);
    ILI9341_WriteData(0x41);
    
    /* Set VCOM control 1 */
    ILI9341_WriteCommand(0xC5);
    ILI9341_WriteData(0x00);
    ILI9341_WriteData(0x48);
    
    /* Set frame rate control */
    ILI9341_WriteCommand(0xB1);
    ILI9341_WriteData(0x00);
    ILI9341_WriteData(0x1B);
    
    /* Set display inversion control */
    ILI9341_WriteCommand(0xB4);
    ILI9341_WriteData(0x00);
    
    /* Set gamma correction */
    ILI9341_WriteCommand(0x26);
    ILI9341_WriteData(0x01);
    
    /* Set positive gamma correction */
    ILI9341_WriteCommand(0xE0);
    ILI9341_WriteData(0x0F);
    ILI9341_WriteData(0x31);
    ILI9341_WriteData(0x2B);
    ILI9341_WriteData(0x0C);
    ILI9341_WriteData(0x0E);
    ILI9341_WriteData(0x08);
    ILI9341_WriteData(0x4E);
    ILI9341_WriteData(0xF1);
    ILI9341_WriteData(0x37);
    ILI9341_WriteData(0x07);
    ILI9341_WriteData(0x10);
    ILI9341_WriteData(0x03);
    ILI9341_WriteData(0x0E);
    ILI9341_WriteData(0x09);
    ILI9341_WriteData(0x00);
    
    /* Set negative gamma correction */
    ILI9341_WriteCommand(0xE1);
    ILI9341_WriteData(0x00);
    ILI9341_WriteData(0x0E);
    ILI9341_WriteData(0x14);
    ILI9341_WriteData(0x03);
    ILI9341_WriteData(0x11);
    ILI9341_WriteData(0x07);
    ILI9341_WriteData(0x31);
    ILI9341_WriteData(0xC1);
    ILI9341_WriteData(0x48);
    ILI9341_WriteData(0x08);
    ILI9341_WriteData(0x0F);
    ILI9341_WriteData(0x0C);
    ILI9341_WriteData(0x31);
    ILI9341_WriteData(0x36);
    ILI9341_WriteData(0x0F);
    
    /* Turn on display */
    ILI9341_WriteCommand(ILI9341_DISPON);
    
    /* Wait for display on */
    for(volatile uint32_t i = 0; i < 500000; i++);
}

/**
  * @brief  Set display window
  * @param  x0: Start X coordinate
  * @param  y0: Start Y coordinate
  * @param  x1: End X coordinate
  * @param  y1: End Y coordinate
  * @retval None
  */
void ILI9341_SetWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    /* Set column address */
    ILI9341_WriteCommand(ILI9341_CASET);
    ILI9341_WriteData16(x0);
    ILI9341_WriteData16(x1);
    
    /* Set row address */
    ILI9341_WriteCommand(ILI9341_RASET);
    ILI9341_WriteData16(y0);
    ILI9341_WriteData16(y1);
    
    /* Prepare to write data */
    ILI9341_WriteCommand(ILI9341_RAMWR);
}

/**
  * @brief  Fill entire screen with color
  * @param  color: 16-bit color value
  * @retval None
  */
void ILI9341_FillScreen(uint16_t color)
{
    ILI9341_FillRect(0, 0, ILI9341_TFTWIDTH, ILI9341_TFTHEIGHT, color);
}

/**
  * @brief  Draw a single pixel
  * @param  x: X coordinate
  * @param  y: Y coordinate
  * @param  color: 16-bit color value
  * @retval None
  */
void ILI9341_DrawPixel(uint16_t x, uint16_t y, uint16_t color)
{
    if (x >= ILI9341_TFTWIDTH || y >= ILI9341_TFTHEIGHT) return;
    
    ILI9341_SetWindow(x, y, x, y);
    ILI9341_WriteData16(color);
}

/**
  * @brief  Draw a line
  * @param  x0: Start X coordinate
  * @param  y0: Start Y coordinate
  * @param  x1: End X coordinate
  * @param  y1: End Y coordinate
  * @param  color: 16-bit color value
  * @retval None
  */
void ILI9341_DrawLine(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color)
{
            int16_t dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
        int16_t dy = (y1 > y0) ? (y1 - y0) : (y0 - y1);
    int16_t sx = (x0 < x1) ? 1 : -1;
    int16_t sy = (y0 < y1) ? 1 : -1;
    int16_t err = dx - dy;
    
    while (1) {
        ILI9341_DrawPixel(x0, y0, color);
        
        if (x0 == x1 && y0 == y1) break;
        
        int16_t e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y0 += sy;
        }
    }
}

/**
  * @brief  Draw a rectangle outline
  * @param  x: X coordinate
  * @param  y: Y coordinate
  * @param  w: Width
  * @param  h: Height
  * @param  color: 16-bit color value
  * @retval None
  */
void ILI9341_DrawRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    ILI9341_DrawLine(x, y, x + w - 1, y, color);
    ILI9341_DrawLine(x, y + h - 1, x + w - 1, y + h - 1, color);
    ILI9341_DrawLine(x, y, x, y + h - 1, color);
    ILI9341_DrawLine(x + w - 1, y, x + w - 1, y + h - 1, color);
}

/**
  * @brief  Fill a rectangle with color
  * @param  x: X coordinate
  * @param  y: Y coordinate
  * @param  w: Width
  * @param  h: Height
  * @param  color: 16-bit color value
  * @retval None
  */
void ILI9341_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    if (x >= ILI9341_TFTWIDTH || y >= ILI9341_TFTHEIGHT) return;
    
    uint16_t x1 = (x + w - 1) >= ILI9341_TFTWIDTH ? ILI9341_TFTWIDTH - 1 : x + w - 1;
    uint16_t y1 = (y + h - 1) >= ILI9341_TFTHEIGHT ? ILI9341_TFTHEIGHT - 1 : y + h - 1;
    
    ILI9341_SetWindow(x, y, x1, y1);
    
    for (uint16_t i = 0; i < (x1 - x + 1) * (y1 - y + 1); i++) {
        ILI9341_WriteData16(color);
    }
}

/**
  * @brief  Draw a circle outline
  * @param  x0: Center X coordinate
  * @param  y0: Center Y coordinate
  * @param  r: Radius
  * @param  color: 16-bit color value
  * @retval None
  */
void ILI9341_DrawCircle(uint16_t x0, uint16_t y0, uint16_t r, uint16_t color)
{
    int16_t x = r;
    int16_t y = 0;
    int16_t err = 0;
    
    while (x >= y) {
        ILI9341_DrawPixel(x0 + x, y0 + y, color);
        ILI9341_DrawPixel(x0 + y, y0 + x, color);
        ILI9341_DrawPixel(x0 - y, y0 + x, color);
        ILI9341_DrawPixel(x0 - x, y0 + y, color);
        ILI9341_DrawPixel(x0 - x, y0 - y, color);
        ILI9341_DrawPixel(x0 - y, y0 - x, color);
        ILI9341_DrawPixel(x0 + y, y0 - x, color);
        ILI9341_DrawPixel(x0 + x, y0 - y, color);
        
        if (err <= 0) {
            y += 1;
            err += 2 * y + 1;
        }
        if (err > 0) {
            x -= 1;
            err -= 2 * x + 1;
        }
    }
}

/**
  * @brief  Fill a circle with color
  * @param  x0: Center X coordinate
  * @param  y0: Center Y coordinate
  * @param  r: Radius
  * @param  color: 16-bit color value
  * @retval None
  */
void ILI9341_FillCircle(uint16_t x0, uint16_t y0, uint16_t r, uint16_t color)
{
    int16_t x = r;
    int16_t y = 0;
    int16_t err = 0;
    
    while (x >= y) {
        ILI9341_DrawLine(x0 - x, y0 + y, x0 + x, y0 + y, color);
        ILI9341_DrawLine(x0 - y, y0 + x, x0 + y, y0 + x, color);
        ILI9341_DrawLine(x0 - x, y0 - y, x0 + x, y0 - y, color);
        ILI9341_DrawLine(x0 - y, y0 - x, x0 + y, y0 - x, color);
        
        if (err <= 0) {
            y += 1;
            err += 2 * y + 1;
        }
        if (err > 0) {
            x -= 1;
            err -= 2 * x + 1;
        }
    }
}

/**
  * @brief  Draw an image
  * @param  x: X coordinate
  * @param  y: Y coordinate
  * @param  w: Width
  * @param  h: Height
  * @param  image: Pointer to image data
  * @retval None
  */
void ILI9341_DrawImage(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint8_t *image)
{
    if (x >= ILI9341_TFTWIDTH || y >= ILI9341_TFTHEIGHT) return;
    
    uint16_t x1 = (x + w - 1) >= ILI9341_TFTWIDTH ? ILI9341_TFTWIDTH - 1 : x + w - 1;
    uint16_t y1 = (y + h - 1) >= ILI9341_TFTHEIGHT ? ILI9341_TFTHEIGHT - 1 : y + h - 1;
    
    ILI9341_SetWindow(x, y, x1, y1);
    
    uint16_t *img_ptr = (uint16_t *)image;
    for (uint16_t i = 0; i < (x1 - x + 1) * (y1 - y + 1); i++) {
        ILI9341_WriteData16(img_ptr[i]);
    }
}

/**
  * @brief  Draw a string
  * @param  x: X coordinate
  * @param  y: Y coordinate
  * @param  str: String to draw
  * @param  color: 16-bit color value
  * @param  bg: Background color
  * @retval None
  */
void ILI9341_DrawString(uint16_t x, uint16_t y, const char *str, uint16_t color, uint16_t bg)
{
    uint16_t x_pos = x;
    
    while (*str) {
        /* Simple 8x8 font implementation */
        for (uint8_t i = 0; i < 8; i++) {
            for (uint8_t j = 0; j < 8; j++) {
                if (*str & (1 << (7 - j))) {
                    ILI9341_DrawPixel(x_pos + j, y + i, color);
                } else if (bg != color) {
                    ILI9341_DrawPixel(x_pos + j, y + i, bg);
                }
            }
        }
        
        x_pos += 8;
        str++;
    }
}

/**
  * @brief  Initialize display (wrapper function)
  * @param  None
  * @retval None
  */
void Display_Init(void)
{
    ILI9341_Init();
}
