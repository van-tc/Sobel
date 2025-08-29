/* Includes ------------------------------------------------------------------*/
#include "ov7670.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

/* OV7670 Configuration Register Values */
static const uint8_t ov7670_config_regs[][2] = {
    {0x12, 0x80},  // COM7: Reset
    {0x11, 0x80},  // CLKRC: PLL input clock = 8MHz
    {0x3A, 0x04},  // TSLB: YUV 422
    {0x12, 0x0E},  // COM7: QVGA, YUV
    {0x8C, 0x00},  // RGB444: Disable
    {0x17, 0x11},  // HSTART: HREF start high 8 bits
    {0x18, 0x61},  // HSTOP: HREF stop high 8 bits
    {0x32, 0xA4},  // HREF: HREF edge offset and low 3 bits
    {0x19, 0x03},  // VSTART: VSYNC start high 8 bits
    {0x1A, 0x7B},  // VSTOP: VSYNC stop high 8 bits
    {0x03, 0x0A},  // VREF: VSYNC low 2 bits
    {0x0C, 0x00},  // COM3: Scaling disabled
    {0x3E, 0x00},  // COM14: Scaling PCLK and DCW disabled
    {0x70, 0x3A},  // SCALING_XSC: Test pattern
    {0x71, 0x35},  // SCALING_YSC: Test pattern
    {0x72, 0x11},  // SCALING_DCWCTR: Test pattern
    {0x73, 0xF0},  // SCALING_PCLK_DIV: Test pattern
    {0xA2, 0x02},  // SCALING_PCLK_DELAY: Test pattern
    {0xFF, 0xFF}   // End marker
};

/* Private function prototypes -----------------------------------------------*/
static void OV7670_Delay(uint32_t delay);
static uint8_t OV7670_I2C_Read(uint8_t reg);
static void OV7670_I2C_Write(uint8_t reg, uint8_t data);

/* Private functions --------------------------------------------------------*/

/**
  * @brief  Delay function
  * @param  delay: Delay value
  * @retval None
  */
static void OV7670_Delay(uint32_t delay)
{
    for(volatile uint32_t i = 0; i < delay; i++);
}

/**
  * @brief  I2C Read operation
  * @param  reg: Register address
  * @retval Register value
  */
static uint8_t OV7670_I2C_Read(uint8_t reg)
{
    uint8_t data = 0;
    
    /* Wait for I2C to be ready */
    while(i2c_flag_get(I2C1, I2C_BUSYF_FLAG));
    
    /* Send start condition */
    i2c_start_generate(I2C1);
    
    /* Wait for start condition */
    while(!i2c_flag_get(I2C1, I2C_STARTF_FLAG));
    
    /* Send device address with write bit */
    i2c_data_send(I2C1, OV7670_ADDR & 0xFE);
    
    /* Wait for address sent */
    while(!i2c_flag_get(I2C1, I2C_ADDR7F_FLAG));
    
    /* Clear address flag */
    i2c_flag_clear(I2C1, I2C_ADDR7F_FLAG);
    
    /* Send register address */
    i2c_data_send(I2C1, reg);
    
    /* Wait for data sent */
    while(!i2c_flag_get(I2C1, I2C_TDC_FLAG));
    
    /* Clear data flag */
    i2c_flag_clear(I2C1, I2C_TDC_FLAG);
    
    /* Send restart condition */
    i2c_start_generate(I2C1);
    
    /* Wait for restart condition */
    while(!i2c_flag_get(I2C1, I2C_STARTF_FLAG));
    
    /* Send device address with read bit */
    i2c_data_send(I2C1, OV7670_ADDR | 0x01);
    
    /* Wait for address sent */
    while(!i2c_flag_get(I2C1, I2C_ADDR7F_FLAG));
    
    /* Clear address flag */
    i2c_flag_clear(I2C1, I2C_ADDR7F_FLAG);
    
    /* Enable acknowledge */
    i2c_ack_enable(I2C1, FALSE);
    
    /* Read data */
    data = i2c_data_receive(I2C1);
    
    /* Wait for data received */
    while(!i2c_flag_get(I2C1, I2C_RDBF_FLAG));
    
    /* Clear data flag */
    i2c_flag_clear(I2C1, I2C_RDBF_FLAG);
    
    /* Send stop condition */
    i2c_stop_generate(I2C1);
    
    /* Enable acknowledge */
    i2c_ack_enable(I2C1, TRUE);
    
    return data;
}

/**
  * @brief  I2C Write operation
  * @param  reg: Register address
  * @param  data: Data to write
  * @retval None
  */
static void OV7670_I2C_Write(uint8_t reg, uint8_t data)
{
    /* Wait for I2C to be ready */
    while(i2c_flag_get(I2C1, I2C_BUSYF_FLAG));
    
    /* Send start condition */
    i2c_start_generate(I2C1);
    
    /* Wait for start condition */
    while(!i2c_flag_get(I2C1, I2C_STARTF_FLAG));
    
    /* Send device address with write bit */
    i2c_data_send(I2C1, OV7670_ADDR & 0xFE);
    
    /* Wait for address sent */
    while(!i2c_flag_get(I2C1, I2C_ADDR7F_FLAG));
    
    /* Clear address flag */
    i2c_flag_clear(I2C1, I2C_ADDR7F_FLAG);
    
    /* Send register address */
    i2c_data_send(I2C1, reg);
    
    /* Wait for data sent */
    while(!i2c_flag_get(I2C1, I2C_TDC_FLAG));
    
    /* Clear data flag */
    i2c_flag_clear(I2C1, I2C_TDC_FLAG);
    
    /* Send data */
    i2c_data_send(I2C1, data);
    
    /* Wait for data sent */
    while(!i2c_flag_get(I2C1, I2C_TDC_FLAG));
    
    /* Clear data flag */
    i2c_flag_clear(I2C1, I2C_TDC_FLAG);
    
    /* Send stop condition */
    i2c_stop_generate(I2C1);
}

/**
  * @brief  Read OV7670 register
  * @param  reg: Register address
  * @retval Register value
  */
uint8_t OV7670_ReadReg(uint8_t reg)
{
    return OV7670_I2C_Read(reg);
}

/**
  * @brief  Write OV7670 register
  * @param  reg: Register address
  * @param  data: Data to write
  * @retval None
  */
void OV7670_WriteReg(uint8_t reg, uint8_t data)
{
    OV7670_I2C_Write(reg, data);
}

/**
  * @brief  Initialize OV7670 camera
  * @param  None
  * @retval None
  */
void OV7670_Init(void)
{
    uint8_t pid, ver;
    uint16_t i = 0;
    
    /* Wait for camera to power up */
    OV7670_Delay(100000);
    
    /* Read Product ID and Version */
    pid = OV7670_ReadReg(OV7670_PID);
    ver = OV7670_ReadReg(OV7670_VER);
    
    /* Check if camera is responding */
    if (pid != 0x76 || ver != 0x73) {
        /* Camera not responding, retry */
        OV7670_Delay(100000);
        pid = OV7670_ReadReg(OV7670_PID);
        ver = OV7670_ReadReg(OV7670_VER);
    }
    
    /* Configure camera registers */
    while (ov7670_config_regs[i][0] != 0xFF) {
        OV7670_WriteReg(ov7670_config_regs[i][0], ov7670_config_regs[i][1]);
        OV7670_Delay(1000);
        i++;
    }
    
    /* Additional delay after configuration */
    OV7670_Delay(100000);
}

/**
  * @brief  Configure OV7670 camera
  * @param  None
  * @retval None
  */
void OV7670_Config(void)
{
    /* Set QVGA resolution (320x240) */
    OV7670_WriteReg(0x12, 0x0E);  // COM7: QVGA, YUV
    
    /* Set YUV422 format */
    OV7670_WriteReg(0x3A, 0x04);  // TSLB: YUV 422
    
    /* Set frame rate */
    OV7670_WriteReg(0x11, 0x80);  // CLKRC: PLL input clock = 8MHz
    
    /* Set color matrix for better color reproduction */
    OV7670_WriteReg(0x4F, 0x80);  // MTX1
    OV7670_WriteReg(0x50, 0x80);  // MTX2
    OV7670_WriteReg(0x51, 0x00);  // MTX3
    OV7670_WriteReg(0x52, 0x22);  // MTX4
    OV7670_WriteReg(0x53, 0x5E);  // MTX5
    OV7670_WriteReg(0x54, 0x80);  // MTX6
    
    /* Set brightness and contrast */
    OV7670_WriteReg(0x55, 0x00);  // BRIGHT: Brightness
    OV7670_WriteReg(0x56, 0x40);  // CONTRAS: Contrast
    
    /* Set saturation */
    OV7670_WriteReg(0x7C, 0x00);  // UVSAT: UV saturation
    OV7670_WriteReg(0x7D, 0x00);  // UVSAT: UV saturation
}

/**
  * @brief  Start camera capture
  * @param  None
  * @retval None
  */
void OV7670_StartCapture(void)
{
    /* Enable camera output */
    OV7670_WriteReg(0x12, 0x0E);  // COM7: QVGA, YUV, enable output
    
    /* Set PCLK polarity */
    OV7670_WriteReg(0x11, 0x80);  // CLKRC: PLL input clock = 8MHz
    
    /* Enable VSYNC and HREF */
    OV7670_WriteReg(0x17, 0x11);  // HSTART: HREF start
    OV7670_WriteReg(0x18, 0x61);  // HSTOP: HREF stop
    OV7670_WriteReg(0x19, 0x03);  // VSTART: VSYNC start
    OV7670_WriteReg(0x1A, 0x7B);  // VSTOP: VSYNC stop
}

/**
  * @brief  Stop camera capture
  * @param  None
  * @retval None
  */
void OV7670_StopCapture(void)
{
    /* Disable camera output */
    OV7670_WriteReg(0x12, 0x80);  // COM7: Reset, disable output
}

/**
  * @brief  Initialize camera (wrapper function)
  * @param  None
  * @retval None
  */
void Camera_Init(void)
{
    OV7670_Init();
    OV7670_Config();
}
