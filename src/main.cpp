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
typedef signed int b32;

#define MINIMUM(a, b) (((a) < (b)) ? (a) : (b))
#define MAXIMUM(a, b) (((a) > (b)) ? (a) : (b))

struct vec3
{
    f32 x, y, z;

    vec3() = default;
    vec3(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    vec3(f32 v) { x = v; y = v; z = v; }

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

vec3& operator+=(vec3 &a, const vec3 &b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
    return(a);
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

vec3& operator/=(vec3 &a, f32 b)
{
    a.x /= b;
    a.y /= b;
    a.z /= b;
    return(a);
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

color Color(vec3 v)
{
    color result = Color((u8)v.x, (u8)v.y, (u8)v.z);
    return(result);
}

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

struct Sphere
{
    vec3 center;
    f32 radius;

    Sphere() = default;
    Sphere(vec3 c, f32 r) { center = c; radius = r; }
};

struct hit_sphere_result
{
    b32 has_hit;
    f32 t;
    vec3 surface_normal;
};
hit_sphere_result RayHitSphere(Sphere sphere, Ray ray)
{
    hit_sphere_result result;

    f32 a = DotProduct(ray.direction, ray.direction);
    f32 b = DotProduct(-2.0f * ray.direction, sphere.center - ray.origin);
    f32 c = DotProduct(sphere.center - ray.origin, sphere.center - ray.origin) - (sphere.radius * sphere.radius);
    f32 determinant = (b*b) - (4.0f * a * c);
    if ( determinant < 0 ) { result.has_hit = 0; return(result); }
    else
    {
        result.has_hit = 1; 
        f32 t1 = (-b + sqrt(determinant)) / (2.0f * a);
        f32 t2 = (-b - sqrt(determinant)) / (2.0f * a);
        result.t = MINIMUM(t1, t2);
        result.surface_normal = Normalize(RayAt(ray, result.t) - sphere.center);
        return(result);
    }
}

f32 GetRandomFloat()
{
    f32 result = (f32)rand() / ((f32)RAND_MAX + 1.0);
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

    Sphere sphere_list[2] =
    {
        { {0.0f, -100.5f, -1.0f}, 100.0f },
        { {0.0f, 0.0f, -1.0f}, 0.5f },
    };
    
    for ( u32 x = 0; x < image_width; x++ )
    {
        for ( u32 y = 0; y < image_height; y++ )
        {
            vec3 pixel_color = vec3(0.0f); u32 sample_count = 32;
            for ( u32 sample_idx = 0; sample_idx < sample_count; sample_idx++)
            {
                vec3 sample_center = { GetRandomFloat() - 0.5f, GetRandomFloat() - 0.5f, 0.0f };
                vec3 pixel_center = pixel_upper_left + (((f32)x + sample_center.x) * pixel_delta_u) + (((f32)y + sample_center.y) * pixel_delta_v);
                Ray r = { camera_center, Normalize(pixel_center - camera_center)};
                vec3 surface_color = vec3(0.0f);
                for ( auto &sphere : sphere_list )
                {
                    f32 closest_hit = FLT_MAX;
                    hit_sphere_result hit_result = RayHitSphere(sphere, r);
                    if(hit_result.has_hit && hit_result.t > 0 && hit_result.t < closest_hit)
                    {
                        closest_hit = hit_result.t;
                        vec3 surface_shade = (hit_result.surface_normal + vec3(1.0f)) * 0.5f * 255.0f;
                        surface_color = surface_shade;
                    }
                }
                pixel_color += surface_color;
            }
            pixel_color /= (f32)sample_count;
            image_data[y * image_width + x] = Color(pixel_color);
        }
    }
    i32 ok = stbi_write_png("output/img.png", image_width, image_height, 4, (u8*)image_data, image_width * 4);
    ASSERT(ok, "stbi_write_png failed.");

    return(0);
}