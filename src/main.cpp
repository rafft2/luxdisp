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

vec3 operator+(const vec3 &a, const vec3 &b)
{
    vec3 result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;
    return(result);
}

vec3 operator-(const vec3 &a, const vec3 &b)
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

vec3 operator*(f32 v, const vec3 &a)
{
    vec3 result = a * v;
    return(result);
}

vec3 operator/(const vec3 &a, f32 v)
{
    vec3 result;
    result.x = a.x / v;
    result.y = a.y / v;
    result.z = a.z / v;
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

vec3 Normalize(vec3 a)
{
    vec3 result = a / Length(a);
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
    u32 image_width = 400;
    f32 aspect_ratio = 16.0f / 9.0f;
    u32 image_height = (u32)((f32)image_width / aspect_ratio);
    color *image_data = (color*)malloc(sizeof(color) * image_width * image_height);
    
    vec3 camera_center = { 0.0f, 0.0f, 0.0f };
    vec3 camera_direction = { 0.0f, 0.0f, -1.0f };
    
    f32 viewport_height = 2.0f;
    f32 viewport_width = viewport_height * aspect_ratio;
    vec3 viewport_u = { viewport_width, 0.0f, 0.0f };
    vec3 viewport_v = { 0.0f, -viewport_height, 0.0f };
    vec3 viewport_upper_left = camera_center + camera_direction - viewport_u/2.0f - viewport_v/2.0f;

    vec3 pixel_delta_u = viewport_u / (f32)image_width;
    vec3 pixel_delta_v = viewport_v / (f32)image_height;
    vec3 pixel_upper_left = viewport_upper_left + 0.5f * (pixel_delta_u + pixel_delta_v);
    
    for ( u32 x = 0; x < image_width; x++ )
    {
        for ( u32 y = 0; y < image_height; y++ )
        {
            vec3 pixel_center = pixel_upper_left + (x * pixel_delta_u) + (y * pixel_delta_v);
            Ray r = { camera_center, Normalize(pixel_center - camera_center)};
            color pixel_color = Color((u8)(r.direction.y * 255.0f));
            image_data[y * image_width + x] = pixel_color;
        }
    }
    i32 ok = stbi_write_png("output/img.png", image_width, image_height, 4, (u8*)image_data, image_width * 4);
    ASSERT(ok, "stbi_write_png failed.");

    return(0);
}