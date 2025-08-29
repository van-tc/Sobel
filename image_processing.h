#ifndef __IMAGE_PROCESSING_H
#define __IMAGE_PROCESSING_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/* Image Processing Constants */
/* Note: IMAGE_WIDTH, IMAGE_HEIGHT, and IMAGE_SIZE are defined in main.h */
#define BUFFER_SIZE            (IMAGE_SIZE * 2)

/* External Buffer Declarations */
/* Note: These buffers are defined in main.h */
extern uint8_t gray_buffer[IMAGE_SIZE];
extern uint8_t edge_buffer[IMAGE_SIZE];
extern uint8_t motion_buffer[IMAGE_SIZE];
extern uint8_t background_buffer[IMAGE_SIZE];
extern uint8_t previous_buffer[IMAGE_SIZE];

/* Sobel Edge Detection Kernels */
extern const int8_t sobel_x[3][3];
extern const int8_t sobel_y[3][3];

/* Image Buffer Structure */
typedef struct {
    uint8_t *data;
    uint16_t width;
    uint16_t height;
    uint16_t size;
} ImageBuffer_t;

/* Function Prototypes */
void Image_Init(void);
void Image_Copy(uint8_t *src, uint8_t *dst, uint16_t size);
void Image_Convert_RGB565_to_Gray(uint8_t *rgb565, uint8_t *gray);
void Image_Convert_Gray_to_RGB565(uint8_t *gray, uint8_t *rgb565);

/* Sobel Edge Detection */
void Sobel_Edge_Detection(uint8_t *input, uint8_t *output);
void Sobel_Apply_Kernel(uint8_t *input, uint8_t *output, const int8_t kernel[3][3]);
uint8_t Sobel_Calculate_Gradient(uint8_t *input, uint16_t x, uint16_t y);

/* Background Subtraction */
void Background_Subtraction(uint8_t *current, uint8_t *background, uint8_t *result);
void Background_Update(uint8_t *current, uint8_t *background, float alpha);

/* Motion Detection */
void Motion_Detection(uint8_t *current, uint8_t *previous, uint8_t *motion);
uint16_t Motion_Calculate_Area(uint8_t *motion);
void Motion_Draw_Bounding_Box(uint8_t *image, uint8_t *motion);

/* Image Enhancement */
void Image_Threshold(uint8_t *input, uint8_t *output, uint8_t threshold);
void Image_Blur(uint8_t *input, uint8_t *output);
void Image_Sharpen(uint8_t *input, uint8_t *output);

/* Utility Functions */
uint8_t Image_Get_Pixel(uint8_t *image, uint16_t x, uint16_t y);
void Image_Set_Pixel(uint8_t *image, uint16_t x, uint16_t y, uint8_t value);
uint16_t Image_Get_Pixel_RGB565(uint8_t *image, uint16_t x, uint16_t y);
void Image_Set_Pixel_RGB565(uint8_t *image, uint16_t x, uint16_t y, uint16_t value);

#ifdef __cplusplus
}
#endif

#endif /* __IMAGE_PROCESSING_H */
