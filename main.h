#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "at32f403a_407_board.h"
#include "at32f403a_407_crm.h"
#include "at32f403a_407_gpio.h"
#include "at32f403a_407_spi.h"
#include "at32f403a_407_i2c.h"
#include "at32f403a_407_usart.h"

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions prototypes ---------------------------------------------*/

/* Camera OV7670 Configuration */
#define IMAGE_WIDTH           64
#define IMAGE_HEIGHT          48
#define IMAGE_SIZE            (IMAGE_WIDTH * IMAGE_HEIGHT)
#define CAMERA_BUFFER_SIZE    (IMAGE_SIZE * 2)  // RGB565 = 16-bit per pixel

/* Display ILI9341 Configuration */
#define DISPLAY_WIDTH         64
#define DISPLAY_HEIGHT        48
#define DISPLAY_BUFFER_SIZE   (IMAGE_SIZE * 2)  // RGB565 = 16-bit per pixel

/* Sobel Edge Detection */
#define SOBEL_THRESHOLD        50
#define MOTION_THRESHOLD       30

/* Pin Definitions */
#define CAMERA_SIOC_PIN       GPIO_PINS_8
#define CAMERA_SIOD_PIN       GPIO_PINS_9
#define CAMERA_VSYNC_PIN      GPIO_PINS_10
#define CAMERA_HREF_PIN       GPIO_PINS_11
#define CAMERA_PCLK_PIN       GPIO_PINS_12
#define CAMERA_DATA_PORT      GPIOA

#define DISPLAY_CS_PIN        GPIO_PINS_4
#define DISPLAY_DC_PIN        GPIO_PINS_5
#define DISPLAY_RST_PIN       GPIO_PINS_6
#define DISPLAY_PORT          GPIOB

/* Function Prototypes */
void SystemClock_Config(void);
void GPIO_Config(void);
void SPI_Config(void);
void I2C_Config(void);
void Camera_Init(void);
void Display_Init(void);
void Sobel_Edge_Detection(uint8_t *input, uint8_t *output);
void Motion_Detection(uint8_t *current, uint8_t *previous, uint8_t *motion);
void Display_Image(uint8_t *image);

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
