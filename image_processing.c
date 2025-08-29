/* Includes ------------------------------------------------------------------*/
#include "image_processing.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

/* Sobel Edge Detection Kernels */
const int8_t sobel_x[3][3] = {
    {-1, 0, 1},
    {-2, 0, 2},
    {-1, 0, 1}
};

const int8_t sobel_y[3][3] = {
    {-1, -2, -1},
    { 0,  0,  0},
    { 1,  2,  1}
};

/* Private function prototypes -----------------------------------------------*/
static uint8_t clamp(int16_t value);
static uint16_t abs_val(int16_t value);

/* Private functions --------------------------------------------------------*/

/**
  * @brief  Clamp value to 0-255 range
  * @param  value: Input value
  * @retval Clamped value
  */
static uint8_t clamp(int16_t value)
{
    if (value < 0) return 0;
    if (value > 255) return 255;
    return (uint8_t)value;
}

/**
  * @brief  Absolute value
  * @param  value: Input value
  * @retval Absolute value
  */
static uint16_t abs_val(int16_t value)
{
    return (value < 0) ? -value : value;
}

/**
  * @brief  Initialize image processing
  * @param  None
  * @retval None
  */
void Image_Init(void)
{
    /* Initialize image processing buffers */
    memset(gray_buffer, 0, IMAGE_SIZE);
    memset(edge_buffer, 0, IMAGE_SIZE);
    memset(motion_buffer, 0, IMAGE_SIZE);
    memset(background_buffer, 0, IMAGE_SIZE);
    memset(previous_buffer, 0, IMAGE_SIZE);
}

/**
  * @brief  Copy image data
  * @param  src: Source buffer
  * @param  dst: Destination buffer
  * @param  size: Buffer size
  * @retval None
  */
void Image_Copy(uint8_t *src, uint8_t *dst, uint16_t size)
{
    memcpy(dst, src, size);
}

/**
  * @brief  Convert RGB565 to grayscale
  * @param  rgb565: RGB565 image buffer
  * @param  gray: Grayscale output buffer
  * @retval None
  */
void Image_Convert_RGB565_to_Gray(uint8_t *rgb565, uint8_t *gray)
{
    uint16_t *rgb_ptr = (uint16_t *)rgb565;
    
    for (uint16_t i = 0; i < IMAGE_SIZE; i++) {
        uint16_t pixel = rgb_ptr[i];
        
        /* Extract RGB components */
        uint8_t r = (pixel >> 11) & 0x1F;
        uint8_t g = (pixel >> 5) & 0x3F;
        uint8_t b = pixel & 0x1F;
        
        /* Convert to 8-bit */
        r = (r << 3) | (r >> 2);
        g = (g << 2) | (g >> 4);
        b = (b << 3) | (b >> 2);
        
        /* Convert to grayscale using luminance formula */
        gray[i] = (uint8_t)(0.299f * r + 0.587f * g + 0.114f * b);
    }
}

/**
  * @brief  Convert grayscale to RGB565
  * @param  gray: Grayscale input buffer
  * @param  rgb565: RGB565 output buffer
  * @retval None
  */
void Image_Convert_Gray_to_RGB565(uint8_t *gray, uint8_t *rgb565)
{
    uint16_t *rgb_ptr = (uint16_t *)rgb565;
    
    for (uint16_t i = 0; i < IMAGE_SIZE; i++) {
        uint8_t gray_val = gray[i];
        
        /* Convert to RGB565 */
        uint16_t r = (gray_val >> 3) & 0x1F;
        uint16_t g = (gray_val >> 2) & 0x3F;
        uint16_t b = (gray_val >> 3) & 0x1F;
        
        rgb_ptr[i] = (r << 11) | (g << 5) | b;
    }
}

/**
  * @brief  Apply Sobel edge detection
  * @param  input: Input grayscale image
  * @param  output: Output edge image
  * @retval None
  */
void Sobel_Edge_Detection(uint8_t *input, uint8_t *output)
{
    /* Apply Sobel X kernel */
    Sobel_Apply_Kernel(input, output, sobel_x);
    
    /* Apply Sobel Y kernel and combine */
    uint8_t temp_buffer[IMAGE_SIZE];
    Sobel_Apply_Kernel(input, temp_buffer, sobel_y);
    
    /* Combine X and Y gradients */
    for (uint16_t i = 0; i < IMAGE_SIZE; i++) {
        uint16_t x_grad = output[i];
        uint16_t y_grad = temp_buffer[i];
        
        /* Calculate gradient magnitude */
        uint16_t magnitude = (uint16_t)sqrt((float)(x_grad * x_grad + y_grad * y_grad));
        
        /* Apply threshold */
        output[i] = (magnitude > SOBEL_THRESHOLD) ? magnitude : 0;
    }
}

/**
  * @brief  Apply Sobel kernel to image
  * @param  input: Input image
  * @param  output: Output image
  * @param  kernel: 3x3 kernel
  * @retval None
  */
void Sobel_Apply_Kernel(uint8_t *input, uint8_t *output, const int8_t kernel[3][3])
{
    for (uint16_t y = 1; y < IMAGE_HEIGHT - 1; y++) {
        for (uint16_t x = 1; x < IMAGE_WIDTH - 1; x++) {
            int16_t sum = 0;
            
            /* Apply kernel */
            for (int8_t ky = -1; ky <= 1; ky++) {
                for (int8_t kx = -1; kx <= 1; kx++) {
                    uint16_t pixel_x = x + kx;
                    uint16_t pixel_y = y + ky;
                    uint8_t pixel_val = Image_Get_Pixel(input, pixel_x, pixel_y);
                    
                    sum += (int16_t)(pixel_val * kernel[ky + 1][kx + 1]);
                }
            }
            
            /* Store result */
            Image_Set_Pixel(output, x, y, clamp(sum));
        }
    }
}

/**
  * @brief  Calculate Sobel gradient at specific pixel
  * @param  input: Input image
  * @param  x: X coordinate
  * @param  y: Y coordinate
  * @retval Gradient magnitude
  */
uint8_t Sobel_Calculate_Gradient(uint8_t *input, uint16_t x, uint16_t y)
{
    if (x < 1 || x >= IMAGE_WIDTH - 1 || y < 1 || y >= IMAGE_HEIGHT - 1) {
        return 0;
    }
    
    int16_t gx = 0, gy = 0;
    
    /* Calculate X gradient */
    gx = -Image_Get_Pixel(input, x-1, y-1) - 2*Image_Get_Pixel(input, x-1, y) - Image_Get_Pixel(input, x-1, y+1) +
          Image_Get_Pixel(input, x+1, y-1) + 2*Image_Get_Pixel(input, x+1, y) + Image_Get_Pixel(input, x+1, y+1);
    
    /* Calculate Y gradient */
    gy = -Image_Get_Pixel(input, x-1, y-1) - 2*Image_Get_Pixel(input, x, y-1) - Image_Get_Pixel(input, x+1, y-1) +
          Image_Get_Pixel(input, x-1, y+1) + 2*Image_Get_Pixel(input, x, y+1) + Image_Get_Pixel(input, x+1, y+1);
    
    /* Calculate magnitude */
    uint16_t magnitude = (uint16_t)sqrt((float)(gx * gx + gy * gy));
    
    return (magnitude > SOBEL_THRESHOLD) ? magnitude : 0;
}

/**
  * @brief  Background subtraction
  * @param  current: Current frame
  * @param  background: Background model
  * @param  result: Subtraction result
  * @retval None
  */
void Background_Subtraction(uint8_t *current, uint8_t *background, uint8_t *result)
{
    for (uint16_t i = 0; i < IMAGE_SIZE; i++) {
        int16_t diff = abs_val((int16_t)current[i] - (int16_t)background[i]);
        result[i] = (diff > MOTION_THRESHOLD) ? diff : 0;
    }
}

/**
  * @brief  Update background model
  * @param  current: Current frame
  * @param  background: Background model
  * @param  alpha: Learning rate
  * @retval None
  */
void Background_Update(uint8_t *current, uint8_t *background, float alpha)
{
    for (uint16_t i = 0; i < IMAGE_SIZE; i++) {
        background[i] = (uint8_t)((1.0f - alpha) * background[i] + alpha * current[i]);
    }
}

/**
  * @brief  Motion detection
  * @param  current: Current frame
  * @param  previous: Previous frame
  * @param  motion: Motion mask
  * @retval None
  */
void Motion_Detection(uint8_t *current, uint8_t *previous, uint8_t *motion)
{
    for (uint16_t i = 0; i < IMAGE_SIZE; i++) {
        int16_t diff = abs_val((int16_t)current[i] - (int16_t)previous[i]);
        motion[i] = (diff > MOTION_THRESHOLD) ? 255 : 0;
    }
}

/**
  * @brief  Calculate motion area
  * @param  motion: Motion mask
  * @retval Motion area in pixels
  */
uint16_t Motion_Calculate_Area(uint8_t *motion)
{
    uint16_t area = 0;
    
    for (uint16_t i = 0; i < IMAGE_SIZE; i++) {
        if (motion[i] > 0) {
            area++;
        }
    }
    
    return area;
}

/**
  * @brief  Draw bounding box around motion
  * @param  image: Image buffer
  * @param  motion: Motion mask
  * @retval None
  */
void Motion_Draw_Bounding_Box(uint8_t *image, uint8_t *motion)
{
    uint16_t min_x = IMAGE_WIDTH, min_y = IMAGE_HEIGHT;
    uint16_t max_x = 0, max_y = 0;
    
    /* Find bounding box */
    for (uint16_t y = 0; y < IMAGE_HEIGHT; y++) {
        for (uint16_t x = 0; x < IMAGE_WIDTH; x++) {
            if (Image_Get_Pixel(motion, x, y) > 0) {
                if (x < min_x) min_x = x;
                if (x > max_x) max_x = x;
                if (y < min_y) min_y = y;
                if (y > max_y) max_y = y;
            }
        }
    }
    
    /* Draw bounding box if motion detected */
    if (min_x < max_x && min_y < max_y) {
        uint16_t *img_ptr = (uint16_t *)image;
        
        /* Draw horizontal lines */
        for (uint16_t x = min_x; x <= max_x; x++) {
            if (min_y < IMAGE_HEIGHT) img_ptr[min_y * IMAGE_WIDTH + x] = 0xF800; // Red
            if (max_y < IMAGE_HEIGHT) img_ptr[max_y * IMAGE_WIDTH + x] = 0xF800; // Red
        }
        
        /* Draw vertical lines */
        for (uint16_t y = min_y; y <= max_y; y++) {
            if (min_x < IMAGE_WIDTH) img_ptr[y * IMAGE_WIDTH + min_x] = 0xF800; // Red
            if (max_x < IMAGE_WIDTH) img_ptr[y * IMAGE_WIDTH + max_x] = 0xF800; // Red
        }
    }
}

/**
  * @brief  Apply threshold to image
  * @param  input: Input image
  * @param  output: Output image
  * @param  threshold: Threshold value
  * @retval None
  */
void Image_Threshold(uint8_t *input, uint8_t *output, uint8_t threshold)
{
    for (uint16_t i = 0; i < IMAGE_SIZE; i++) {
        output[i] = (input[i] > threshold) ? 255 : 0;
    }
}

/**
  * @brief  Apply blur filter
  * @param  input: Input image
  * @param  output: Output image
  * @retval None
  */
void Image_Blur(uint8_t *input, uint8_t *output)
{
    for (uint16_t y = 1; y < IMAGE_HEIGHT - 1; y++) {
        for (uint16_t x = 1; x < IMAGE_WIDTH - 1; x++) {
            uint32_t sum = 0;
            
            /* 3x3 average filter */
            for (int8_t ky = -1; ky <= 1; ky++) {
                for (int8_t kx = -1; kx <= 1; kx++) {
                    sum += Image_Get_Pixel(input, x + kx, y + ky);
                }
            }
            
            Image_Set_Pixel(output, x, y, sum / 9);
        }
    }
}

/**
  * @brief  Apply sharpen filter
  * @param  input: Input image
  * @param  output: Output image
  * @retval None
  */
void Image_Sharpen(uint8_t *input, uint8_t *output)
{
    const int8_t sharpen_kernel[3][3] = {
        { 0, -1,  0},
        {-1,  5, -1},
        { 0, -1,  0}
    };
    
    for (uint16_t y = 1; y < IMAGE_HEIGHT - 1; y++) {
        for (uint16_t x = 1; x < IMAGE_WIDTH - 1; x++) {
            int16_t sum = 0;
            
            /* Apply sharpen kernel */
            for (int8_t ky = -1; ky <= 1; ky++) {
                for (int8_t kx = -1; kx <= 1; kx++) {
                    sum += (int16_t)(Image_Get_Pixel(input, x + kx, y + ky) * sharpen_kernel[ky + 1][kx + 1]);
                }
            }
            
            Image_Set_Pixel(output, x, y, clamp(sum));
        }
    }
}

/**
  * @brief  Get pixel value from grayscale image
  * @param  image: Image buffer
  * @param  x: X coordinate
  * @param  y: Y coordinate
  * @retval Pixel value
  */
uint8_t Image_Get_Pixel(uint8_t *image, uint16_t x, uint16_t y)
{
    if (x >= IMAGE_WIDTH || y >= IMAGE_HEIGHT) return 0;
    return image[y * IMAGE_WIDTH + x];
}

/**
  * @brief  Set pixel value in grayscale image
  * @param  image: Image buffer
  * @param  x: X coordinate
  * @param  y: Y coordinate
  * @param  value: Pixel value
  * @retval None
  */
void Image_Set_Pixel(uint8_t *image, uint16_t x, uint16_t y, uint8_t value)
{
    if (x >= IMAGE_WIDTH || y >= IMAGE_HEIGHT) return;
    image[y * IMAGE_WIDTH + x] = value;
}

/**
  * @brief  Get pixel value from RGB565 image
  * @param  image: Image buffer
  * @param  x: X coordinate
  * @param  y: Y coordinate
  * @retval Pixel value (RGB565)
  */
uint16_t Image_Get_Pixel_RGB565(uint8_t *image, uint16_t x, uint16_t y)
{
    if (x >= IMAGE_WIDTH || y >= IMAGE_HEIGHT) return 0;
    uint16_t *img_ptr = (uint16_t *)image;
    return img_ptr[y * IMAGE_WIDTH + x];
}

/**
  * @brief  Set pixel value in RGB565 image
  * @param  image: Image buffer
  * @param  x: X coordinate
  * @param  y: Y coordinate
  * @param  value: Pixel value (RGB565)
  * @retval None
  */
void Image_Set_Pixel_RGB565(uint8_t *image, uint16_t x, uint16_t y, uint16_t value)
{
    if (x >= IMAGE_WIDTH || y >= IMAGE_HEIGHT) return;
    uint16_t *img_ptr = (uint16_t *)image;
    img_ptr[y * IMAGE_WIDTH + x] = value;
}
