/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "ov7670.h"
#include "ili9341.h"
#include "image_processing.h"
#include <string.h>
#include <stdio.h>

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
uint8_t camera_buffer[CAMERA_BUFFER_SIZE];
uint8_t display_buffer[DISPLAY_BUFFER_SIZE];
uint8_t gray_buffer[IMAGE_SIZE];
uint8_t edge_buffer[IMAGE_SIZE];
uint8_t motion_buffer[IMAGE_SIZE];
uint8_t background_buffer[IMAGE_SIZE];
uint8_t previous_buffer[IMAGE_SIZE];

uint8_t frame_count = 0;
uint8_t motion_detected = 0;
uint16_t motion_area = 0;

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void GPIO_Config(void);
void SPI_Config(void);
void I2C_Config(void);
void Timer_Config(void);
void Process_Frame(void);
void Display_Results(void);

/* Private functions --------------------------------------------------------*/

/**
  * @brief  Main program
  * @param  None
  * @retval None
  */
int main(void)
{
    /* MCU Configuration--------------------------------------------------------*/
    
    /* Reset of all peripherals, Initializes the Flash interface and the Systick */
    at32_board_init();
    
    /* Configure the system clock */
    SystemClock_Config();
    
    /* Initialize all configured peripherals */
    GPIO_Config();
    SPI_Config();
    I2C_Config();
    
    /* Debug LED: Step 1 - Start */
    gpio_bits_set(GPIOC, GPIO_PINS_0);
    
    /* Initialize camera and display */
    Camera_Init();
    
    /* Debug LED: Step 2 - Camera initialized */
    gpio_bits_reset(GPIOC, GPIO_PINS_0);
    gpio_bits_set(GPIOC, GPIO_PINS_1);
    
    /* Debug LED: Display init starting */
    gpio_bits_set(GPIOC, GPIO_PINS_2);
    
    Display_Init();
    
    /* Debug LED: Step 3 - Display initialized */
    gpio_bits_reset(GPIOC, GPIO_PINS_1 | GPIO_PINS_2);
    gpio_bits_set(GPIOC, GPIO_PINS_0);
    
    /* Initialize image processing */
    Image_Init();
    
    /* Debug LED: Step 4 - All initialized */
    gpio_bits_reset(GPIOC, GPIO_PINS_0);
    gpio_bits_set(GPIOC, GPIO_PINS_1);
    
    /* Debug: Simple display test with LED feedback */
    gpio_bits_set(GPIOC, GPIO_PINS_0);  /* LED on = starting red */
    ILI9341_FillScreen(ILI9341_RED);
    
    /* Wait a bit and check if red was displayed */
    for(volatile uint32_t i = 0; i < 3000000; i++);
    
    /* Fill with blue */
    gpio_bits_set(GPIOC, GPIO_PINS_1);  /* LED on = blue */
    ILI9341_FillScreen(ILI9341_BLUE);
    
    /* Wait a bit and check if blue was displayed */
    for(volatile uint32_t i = 0; i < 3000000; i++);
    
    /* Fill with green */
    gpio_bits_set(GPIOC, GPIO_PINS_2);  /* LED on = green */
    ILI9341_FillScreen(ILI9341_GREEN);
    
    /* Wait a bit and check if green was displayed */
    for(volatile uint32_t i = 0; i < 3000000; i++);
    
    /* Fill with white */
    gpio_bits_reset(GPIOC, GPIO_PINS_0 | GPIO_PINS_1 | GPIO_PINS_2);  /* All LEDs off = white */
    ILI9341_FillScreen(ILI9341_WHITE);
    
    /* Wait a bit and check if white was displayed */
    for(volatile uint32_t i = 0; i < 3000000; i++);
    
    /* Fill with black */
    gpio_bits_set(GPIOC, GPIO_PINS_0 | GPIO_PINS_1 | GPIO_PINS_2);  /* All LEDs on = black */
    ILI9341_FillScreen(ILI9341_BLACK);
    
    /* Display test text */
    ILI9341_DrawString(10, 10, "DISPLAY TEST", ILI9341_WHITE, ILI9341_BLACK);
    ILI9341_DrawString(10, 30, "If you see this, SPI works!", ILI9341_WHITE, ILI9341_BLACK);
    ILI9341_DrawString(10, 50, "AT32F403A + ILI9341", ILI9341_WHITE, ILI9341_BLACK);
    
    /* Start camera capture */
    OV7670_StartCapture();
    
    /* Infinite loop */
    while (1)
    {
        /* Toggle LED for debug */
        gpio_bits_toggle(GPIOC, GPIO_PINS_0);
        
        /* Process camera frame */
        Process_Frame();
        
        /* Display results */
        Display_Results();
        
        /* Update frame counter */
        frame_count++;
        
        /* Small delay */
        for(volatile uint32_t i = 0; i < 100000; i++);
    }
}

/**
  * @brief  System Clock Configuration
  * @param  None
  * @retval None
  */
void SystemClock_Config(void)
{
    /* Enable HSE */
    crm_clock_source_enable(CRM_CLOCK_SOURCE_HEXT, TRUE);
    
    /* Wait for HSE to be ready */
    while(crm_hext_stable_wait() == ERROR);
    
    /* Configure PLL */
    crm_pll_config(CRM_PLL_SOURCE_HEXT, CRM_PLL_MULT_8, CRM_PLL_OUTPUT_RANGE_GT72MHZ);
    
    /* Enable PLL - using direct register access since crm_pll_enable doesn't exist */
    CRM->ctrl_bit.pllen = TRUE;
    
    /* Wait for PLL to be ready */
    while(CRM->ctrl_bit.pllstbl != SET);
    
    /* Select PLL as system clock source */
    crm_sysclk_switch(CRM_CLOCK_SOURCE_PLL);
    
    /* Wait for PLL to be selected */
    while(crm_sysclk_switch_status_get() != CRM_CLOCK_SOURCE_PLL);
    
    /* Configure AHB, APB1, APB2 dividers */
    crm_ahb_div_set(CRM_AHB_DIV_1);
    crm_apb1_div_set(CRM_APB1_DIV_2);
    crm_apb2_div_set(CRM_APB2_DIV_1);
}

/**
  * @brief  GPIO Configuration
  * @param  None
  * @retval None
  */
void GPIO_Config(void)
{
    gpio_init_type gpio_init_struct;
    
    /* Enable GPIO clocks */
    crm_periph_clock_enable(CRM_GPIOA_PERIPH_CLOCK, TRUE);
    crm_periph_clock_enable(CRM_GPIOB_PERIPH_CLOCK, TRUE);
    crm_periph_clock_enable(CRM_GPIOC_PERIPH_CLOCK, TRUE);
    
    /* Configure camera control pins (PA8-PA12) - SIOC, SIOD, VSYNC, HREF, PCLK */
    gpio_init_struct.gpio_pins = CAMERA_SIOC_PIN | CAMERA_SIOD_PIN | CAMERA_VSYNC_PIN | 
                                 CAMERA_HREF_PIN | CAMERA_PCLK_PIN;
    gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;
    gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
    gpio_init_struct.gpio_out_type = GPIO_OUTPUT_OPEN_DRAIN;
    gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_MODERATE;
    gpio_init(CAMERA_DATA_PORT, &gpio_init_struct);
    
    /* Configure camera data pins (PA0-PA7) - D0 to D7 */
    gpio_init_struct.gpio_pins = GPIO_PINS_0 | GPIO_PINS_1 | GPIO_PINS_2 | GPIO_PINS_3 |
                                 GPIO_PINS_4 | GPIO_PINS_5 | GPIO_PINS_6 | GPIO_PINS_7;
    gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;
    gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
    gpio_init_struct.gpio_out_type = GPIO_OUTPUT_OPEN_DRAIN;
    gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_MODERATE;
    gpio_init(CAMERA_DATA_PORT, &gpio_init_struct);
    
    /* Configure display control pins (PB4, PB5, PB6) */
    gpio_init_struct.gpio_pins = DISPLAY_CS_PIN | DISPLAY_DC_PIN | DISPLAY_RST_PIN;
    gpio_init_struct.gpio_mode = GPIO_MODE_OUTPUT;
    gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
    gpio_init_struct.gpio_out_type = GPIO_OUTPUT_PUSH_PULL;
    gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_MODERATE;
    gpio_init(DISPLAY_PORT, &gpio_init_struct);
    
    /* Set initial values for display pins */
    gpio_bits_set(DISPLAY_PORT, DISPLAY_CS_PIN);   /* CS high = deselect */
    gpio_bits_reset(DISPLAY_PORT, DISPLAY_DC_PIN); /* DC low = command mode */
    gpio_bits_set(DISPLAY_PORT, DISPLAY_RST_PIN);  /* RST high = normal */
    
    /* Configure SPI pins (PB13, PB15) for SPI2 - no conflict with camera */
    gpio_init_struct.gpio_pins = GPIO_PINS_13 | GPIO_PINS_15;
    gpio_init_struct.gpio_mode = GPIO_MODE_MUX;
    gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
    gpio_init_struct.gpio_out_type = GPIO_OUTPUT_PUSH_PULL;
    gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_MODERATE;
    gpio_init(GPIOB, &gpio_init_struct);
    
    /* Configure LED debug pins (PC0, PC1, PC2) - moved from PA0-PA2 to avoid camera conflict */
    gpio_init_struct.gpio_pins = GPIO_PINS_0 | GPIO_PINS_1 | GPIO_PINS_2;
    gpio_init_struct.gpio_mode = GPIO_MODE_OUTPUT;
    gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
    gpio_init_struct.gpio_out_type = GPIO_OUTPUT_PUSH_PULL;
    gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_MODERATE;
    gpio_init(GPIOC, &gpio_init_struct);
}

/**
  * @brief  SPI Configuration
  * @param  None
  * @retval None
  */
void SPI_Config(void)
{
    spi_init_type spi_init_struct;
    
    /* Enable SPI2 clock */
    crm_periph_clock_enable(CRM_SPI2_PERIPH_CLOCK, TRUE);
    
    /* Configure SPI2 - very slow for display compatibility */
    spi_init_struct.transmission_mode = SPI_TRANSMIT_FULL_DUPLEX;
    spi_init_struct.master_slave_mode = SPI_MODE_MASTER;
    spi_init_struct.mclk_freq_division = SPI_MCLK_DIV_256;  /* Very slow for testing */
    spi_init_struct.first_bit_transmission = SPI_FIRST_BIT_MSB;
    
    spi_init(SPI2, &spi_init_struct);
    spi_enable(SPI2, TRUE);
    
    /* Wait a bit for SPI to stabilize */
    for(volatile uint32_t i = 0; i < 100000; i++);
}

/**
  * @brief  I2C Configuration
  * @param  None
  * @retval None
  */
void I2C_Config(void)
{
    /* Enable I2C clock */
    crm_periph_clock_enable(CRM_I2C1_PERIPH_CLOCK, TRUE);
    
    /* Configure I2C - simplified configuration */
    i2c_init(I2C1, I2C_FSMODE_DUTY_2_1, 100000);
    i2c_enable(I2C1, TRUE);
}



/**
  * @brief  Process camera frame
  * @param  None
  * @retval None
  */
void Process_Frame(void)
{
    /* Copy current frame to previous buffer */
    if (frame_count > 0) {
        Image_Copy(camera_buffer, previous_buffer, CAMERA_BUFFER_SIZE);
    }
    
    /* Convert RGB565 to grayscale */
    Image_Convert_RGB565_to_Gray(camera_buffer, gray_buffer);
    
    /* Apply Sobel edge detection */
    Sobel_Edge_Detection(gray_buffer, edge_buffer);
    
    /* Detect motion */
    if (frame_count > 0) {
        Motion_Detection(gray_buffer, previous_buffer, motion_buffer);
        motion_area = Motion_Calculate_Area(motion_buffer);
        motion_detected = (motion_area > MOTION_THRESHOLD) ? 1 : 0;
    }
    
    /* Update background model */
    if (frame_count == 0) {
        Image_Copy(gray_buffer, background_buffer, IMAGE_SIZE);
    } else {
        Background_Update(gray_buffer, background_buffer, 0.1f);
    }
}

/**
  * @brief  Display results on screen
  * @param  None
  * @retval None
  */
void Display_Results(void)
{
    char status_str[50];
    
    /* Display edge detection result */
    Image_Convert_Gray_to_RGB565(edge_buffer, display_buffer);
    ILI9341_DrawImage(0, 60, IMAGE_WIDTH, IMAGE_HEIGHT, display_buffer);
    
    /* Display status information */
    sprintf(status_str, "Frame: %d", frame_count);
    ILI9341_DrawString(10, 310, status_str, ILI9341_WHITE, ILI9341_BLACK);
    
    sprintf(status_str, "Motion: %s", motion_detected ? "YES" : "NO");
    ILI9341_DrawString(10, 330, status_str, motion_detected ? ILI9341_RED : ILI9341_GREEN, ILI9341_BLACK);
    
    sprintf(status_str, "Area: %d", motion_area);
    ILI9341_DrawString(10, 350, status_str, ILI9341_WHITE, ILI9341_BLACK);
    
    /* Draw motion bounding box if motion detected */
    if (motion_detected) {
        Motion_Draw_Bounding_Box(display_buffer, motion_buffer);
        ILI9341_DrawImage(0, 60, IMAGE_WIDTH, IMAGE_HEIGHT, display_buffer);
    }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t* file, uint32_t line)
{
    /* User can add his own implementation to report the file name and line number */
    while (1)
    {
    }
}
#endif
