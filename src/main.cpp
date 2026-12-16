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

typedef signed int i32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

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

struct vec3
{
    f32 x, y, z;

    vec3() = default;
    vec3(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    
    f32 &operator[] (int i) { return((&x)[i]); }
    vec3 operator-()
    {
        vec3 result = { -x, -y, -z };
        return(result);
    }
};

vec3 operator+(vec3 &a, vec3 b)
{
    vec3 result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;
    return(result);
}

vec3 operator-(vec3 &a, vec3 b)
{
    vec3 result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    result.z = a.z - b.z;
    return(result);
}

vec3 operator*(const vec3 &a, f32 v)
{
    vec3 result;
    result.x = a.x * v;
    result.y = a.y * v;
    result.z = a.z * v;
    return(result);
}

f32 DotProduct(vec3 a, vec3 b)
{
    f32 result = a.x * b.x + a.y * b.y + a.z * b.z;
    return(result);
}

f32 LengthSquared(vec3 a)
{
    f32 result = DotProduct(a, a);
    return(result);
}

f32 Length(vec3 a)
{
    f32 result = std::sqrt(LengthSquared(a));
    return(result);
}

void VecPrintDebug(vec3 a) { printf("vec3 { x: %f, y: %f, z: %f }\n", a.x, a.y, a.z); }

struct Ray
{
    vec3 origin;
    vec3 direction;

    Ray() = default;
    Ray(vec3 o, vec3 d) { origin = o; direction = d; }
};

vec3 RayAt(Ray r, f32 t)
{
    vec3 result = r.origin + r.direction * t;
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
    i32 ok = stbi_write_png("output/img.png", image_width, image_height, 4, (u8*)image_data, 4);
    ASSERT(ok, "stbi_write_png failed.");

    Ray r = { { 2.0f, 3.0f, 5.0f }, { -1.0f, 2.0f, 1.5f } };
    f32 t = -2.0f;
    VecPrintDebug(RayAt(r, t));
    VecPrintDebug(r.origin);
    VecPrintDebug(r.direction);

    return(0);
}