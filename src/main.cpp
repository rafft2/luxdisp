#include "stdio.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#ifdef ASSERT_ENABLED
    #define ASSERT(cond, msg)\
        do\
        {\
            if(!(cond))\
            {\
                printf("Assert fired:\n\t%s.\nAt %s line %d\n", msg, __FILE__, __LINE__);\
                exit(0);\
            }\
        } while(0)
#else
    #define ASSERT(cond, msg)
#endif

typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

struct color
{
    u8 r, g, b, a;
};

color Color(u8 r, u8 g, u8 b, u8 a)
{
    color result = { r, g, b, a };
    return(result);
}
color Color(u8 r, u8 g, u8 b)
{
    color result = Color(r, g, b, 255);
    return(result);
}
color Color(u8 v)
{
    color result = Color(v, v, v);
    return(result);
}

int main(void)
{
    u32 image_width = 400; u32 image_height = 225;
    color *image_data = (color*)malloc(sizeof(color) * image_width * image_height);
    for ( u32 x = 0; x < image_width; x++ )
    {
        for ( u32 y = 0; y < image_height; y++ )
        {
            image_data[y * image_width + x] = Color(60, 120, 40);
        }
    }
    s32 ok = stbi_write_png("output/img.png", image_width, image_height, 4, (u8*)image_data, 4);
    ASSERT(ok, "stbi_write_png failed.");

    return(0);
}