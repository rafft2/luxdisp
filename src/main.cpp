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
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef signed int b32;

#define MINIMUM(a, b) (((a) < (b)) ? (a) : (b))
#define MAXIMUM(a, b) (((a) > (b)) ? (a) : (b))

#define PI32 3.14159265359f
#define RAD_FROM_DEG(degrees) ((degrees) * PI32 / 180.0f)
#define DEG_FROM_RAD(radians) ((radians) * 180.0f / PI32)

#define HIT_EPSILON 1e-5f
#define OFFSET_EPSILON 1e-4f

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

vec3 operator*(const vec3 &a, const vec3 &b)
{
    vec3 result;
    result.x = a.x * b.x;
    result.y = a.y * b.y;
    result.z = a.z * b.z;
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

vec3 CrossProduct(vec3 a, vec3 b)
{
    vec3 result;
    result.x = a.y * b.z - a.z * b.y;
    result.y = a.z * b.x - a.x * b.z;
    result.z = a.x * b.y - a.y * b.x;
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
    color result = Color((u8)(v.x * 255.0f), (u8)(v.y * 255.0f), (u8)(v.z * 255.0f));
    return(result);
}

f32 GammaFromLinear(f32 linear)
{
    f32 result = linear > 0 ? sqrt(linear) : 0;
    return(result);
}

vec3 GammaFromLinear(vec3 linear)
{
    vec3 result;
    result.x = GammaFromLinear(linear.x);
    result.y = GammaFromLinear(linear.y);
    result.z = GammaFromLinear(linear.z);
    return(result);
}

enum RayKind : u8
{
    RayKind_Primary = 0,
    RayKind_Shadow,

    RayKind_Count
};
struct Ray
{
    vec3 origin;
    vec3 direction;
    RayKind kind;

    Ray() = default;
    Ray(vec3 o, vec3 d) { origin = o; direction = d; kind = RayKind_Primary; }
    Ray(vec3 o, vec3 d, RayKind kind) { origin = o; direction = d; kind = kind; }
};

vec3 RayAt(Ray r, f32 t)
{
    vec3 result = r.origin + r.direction * t;
    return(result);
}

enum MaterialType : u16
{
    MaterialType_Diffuse = 0,
    MaterialType_Metal,
    MaterialType_Dielectric,

    MateralType_Count
};
struct Material
{
    MaterialType type;
    vec3 albedo;
    f32 roughness;
    f32 refraction_index;

    Material() = default;
    Material(MaterialType t, vec3 a) { type = t; albedo = a; roughness = 0.0f; refraction_index = 1.0f; }
    Material(MaterialType t, vec3 a, f32 r) { type = t; albedo = a; roughness = r; refraction_index = 1.0f; }
    Material(MaterialType t, vec3 a, f32 r, f32 ridx) { type = t; albedo = a; roughness = r; refraction_index = ridx; }
};
vec3 sky_color = vec3(0.8f, 0.8f, 1.0f);
vec3 black_color = vec3(0.0f);
Material materials[16];

struct Light
{
    vec3 position;
    vec3 color;

    Light() = default;
};
Light lights[16];

f32 RandomFloat()
{
    f32 result = (f32)rand() / ((f32)RAND_MAX + 1.0);
    return(result);
}
f32 RandomFloat(f32 min, f32 max)
{
    f32 result = RandomFloat() * (max - min) + min;
    return(result);
}

vec3 RandomVec3()
{
    vec3 result = { RandomFloat(), RandomFloat(), RandomFloat() };
    return(result);
}
vec3 RandomVec3(f32 min, f32 max)
{
    vec3 result = { RandomFloat(min, max), RandomFloat(min, max), RandomFloat(min, max) };
    return(result);
}

b32 NearZero(f32 value)
{
    if(fabsf(value) <= FLT_EPSILON * 5.0f) { return(1); }
    else { return(0); }
}
b32 NearZero(vec3 a)
{
    if(NearZero(a.x) && NearZero(a.y) && NearZero(a.z)) { return(1); }
    else { return(0); }
}

vec3 RandomUnitVec3()
{
    while ( true )
    {
        vec3 test_vec = RandomVec3(-1.0f, 1.0f);
        f32 length_squared = LengthSquared(test_vec);
        if(!NearZero(length_squared) && length_squared <= 1.0f)
        {
            vec3 result = test_vec / sqrt(length_squared);
            return(result);
        }
    }
}

vec3 RandomVec3OnHemisphere(vec3 normal)
{
    vec3 unit_sphere_vec = RandomUnitVec3();
    if(DotProduct(unit_sphere_vec, normal) > 0.0f) { return(unit_sphere_vec); }
    else { return(-unit_sphere_vec); }
}

vec3 Reflect(vec3 v, vec3 n)
{
    vec3 result = v - 2.0f * DotProduct(v, n) * n;
    return(result);
}

vec3 Refract(vec3 v, vec3 n, f32 refraction_ratio)
{
    f32 cos_theta = MINIMUM(DotProduct(-v, n), 1.0f);
    vec3 perp_component = refraction_ratio * (v + cos_theta * n);
    vec3 parallel_component = -std::sqrt(std::fabs(1.0f - LengthSquared(perp_component))) * n;
    vec3 result = perp_component + parallel_component;
    return(result);
}

enum HittableType : u8
{
    HittableType_Sphere = 0,
    HittableType_Triangle,
    HittableType_Box,

    HittableType_Count
};
struct Sphere { vec3 center; f32 radius; };
struct Triangle { vec3 a, b, c; };
struct Box { vec3 min_corner, max_corner; };

struct HittableThing
{
    HittableType type;
    u32 material_idx;
    union
    {
        Sphere sphere;
        Triangle triangle;
        Box box;
    };
};

HittableThing MakeSphere(vec3 center, f32 radius, u32 material_idx)
{
    HittableThing result;
    result.type = HittableType_Sphere;
    result.material_idx = material_idx;
    result.sphere.center = center;
    result.sphere.radius = radius;
    return(result);
}

HittableThing MakeTriangle(vec3 a, vec3 b, vec3 c, u32 material_idx)
{
    HittableThing result;
    result.type = HittableType_Triangle;
    result.material_idx = material_idx;
    result.triangle.a = a;
    result.triangle.b = b;
    result.triangle.c = c;
    return(result);
}
HittableThing MakeTriangle(Triangle triangle, u32 material_idx)
{
    HittableThing result;
    result.type = HittableType_Triangle;
    result.material_idx = material_idx;
    result.triangle = triangle;
    return(result);
}

HittableThing MakeBox(vec3 min_corner, vec3 max_corner, u32 material_idx)
{
    HittableThing result;
    result.type = HittableType_Box;
    result.material_idx = material_idx;
    result.box.min_corner = min_corner;
    result.box.max_corner = max_corner;
    return(result);
}

struct TriangleMesh
{
    vec3 *vertices; u32 vertex_count;
    u32 *indices; u32 index_count;

    TriangleMesh() = default;
};

TriangleMesh MakeMeshFromFile(const char *filename)
{
    FILE *f = fopen(filename, "r");
    ASSERT(f, "cannot open file.");
    char line[256]; u32 vertex_count = 0; u32 index_count = 0;
    while ( fgets(line, 128, f) != NULL )
    {
        if(line[0] == 'v') { vertex_count++; }
        else if(line[0] == 'f') { index_count += 3; }
    }

    fseek(f, 0, SEEK_SET);
    vec3 *vertices = (vec3*)malloc((vertex_count + 1) * sizeof(vec3));
    u32 *indices = (u32*)malloc(index_count * sizeof(u32));
    u32 vidx = 1; u32 fidx = 0;
    while ( fgets(line, 256, f) != NULL )
    {
        if ( line[0] == 'v' )
        {
            f32 x, y, z;
            if(sscanf(line + 1, "%f %f %f", &x, &y, &z) != 3) { printf("error with mesh file vertices.\n"); }
            vertices[vidx++] = {x, y, z};
        }
        else if ( line[0] == 'f' )
        {
            u32 a, b, c;
            if(sscanf(line + 1, "%u %u %u", &a, &b, &c) != 3) { printf("error with mesh file faces.\n"); }
            indices[fidx++] = a;
            indices[fidx++] = b;
            indices[fidx++] = c;
        }
    }
    fclose(f);

    TriangleMesh result = { vertices, vertex_count, indices, index_count };
    return(result);
}

// TODO: Build an actual acceleration structure then traverse with:
//      ray intersect root
//          if miss, continue
//          if hit internal node, push every children
//          if hit leaf, hit every HittableThing inside with RayIntersectThing
//              return best HitResult
//                 
struct SceneNode
{
    Box bounding_box;

    // TODO: SceneNode *Children

    HittableThing *things;
    u32 things_count;
};

SceneNode MakeSceneNode(u32 capacity)
{
    SceneNode result;
    result.bounding_box = { { FLT_MAX, FLT_MAX, FLT_MAX }, { -FLT_MAX, -FLT_MAX, -FLT_MAX } };
    result.things_count = 0;
    result.things = (HittableThing*)malloc(sizeof(HittableThing) * capacity);
    return(result);
}

void PushSphereToNode(SceneNode *node, HittableThing thing)
{
    node->things[node->things_count++] = thing;
    node->bounding_box.min_corner.x = MINIMUM(node->bounding_box.min_corner.x, thing.sphere.center.x - thing.sphere.radius);
    node->bounding_box.min_corner.y = MINIMUM(node->bounding_box.min_corner.y, thing.sphere.center.y - thing.sphere.radius);
    node->bounding_box.min_corner.z = MINIMUM(node->bounding_box.min_corner.z, thing.sphere.center.z - thing.sphere.radius);
    node->bounding_box.max_corner.x = MAXIMUM(node->bounding_box.max_corner.x, thing.sphere.center.x + thing.sphere.radius);
    node->bounding_box.max_corner.y = MAXIMUM(node->bounding_box.max_corner.y, thing.sphere.center.y + thing.sphere.radius);
    node->bounding_box.max_corner.z = MAXIMUM(node->bounding_box.max_corner.z, thing.sphere.center.z + thing.sphere.radius);
}

SceneNode MakeSceneNode(TriangleMesh mesh)
{
    vec3 min_corner = mesh.vertices[0];
    vec3 max_corner = mesh.vertices[0];
    for ( u32 i = 0; i < mesh.vertex_count; i++ )
    {
        min_corner.x = MINIMUM(min_corner.x, mesh.vertices[i].x);
        min_corner.y = MINIMUM(min_corner.y, mesh.vertices[i].y);
        min_corner.z = MINIMUM(min_corner.z, mesh.vertices[i].z);

        max_corner.x = MAXIMUM(max_corner.x, mesh.vertices[i].x);
        max_corner.y = MAXIMUM(max_corner.y, mesh.vertices[i].y);
        max_corner.z = MAXIMUM(max_corner.z, mesh.vertices[i].z);
    }
    Box bounding_box = { min_corner, max_corner };
    u32 count = mesh.index_count / 3;
    HittableThing *things = (HittableThing*)malloc(sizeof(HittableThing) * count);
    u32 things_count = 0;
    for ( u32 i = 0; i < mesh.index_count; i += 3 )
    {
        u32 idx0 = mesh.indices[i]; 
        u32 idx1 = mesh.indices[i + 1];
        u32 idx2 = mesh.indices[i + 2];

        Triangle t = { mesh.vertices[idx0], mesh.vertices[idx1], mesh.vertices[idx2] };
        things[things_count++] = MakeTriangle(t, 0);
    }
    
    SceneNode result = { bounding_box, things, things_count };
    return(result);
}

struct HitResult
{
    b32 has_hit;
    f32 t;
    vec3 position;
    vec3 normal;
    u32 material_idx;
};

HitResult RayIntersectSphere(Ray ray, Sphere sphere)
{
    HitResult result;
    f32 a = DotProduct(ray.direction, ray.direction);
    f32 b = DotProduct(-2.0f * ray.direction, sphere.center - ray.origin);
    f32 c = DotProduct(sphere.center - ray.origin, sphere.center - ray.origin) - (sphere.radius * sphere.radius);
    f32 determinant = (b*b) - (4.0f * a * c);
    if ( determinant < 0 ) { result.has_hit = 0; return(result); }
    else
    {
        f32 t1 = (-b + sqrt(determinant)) / (2.0f * a);
        f32 t2 = (-b - sqrt(determinant)) / (2.0f * a);
        f32 t = MINIMUM(t1, t2);
        if (t <= HIT_EPSILON) { t = MAXIMUM(t1, t2); }
        if (t <= HIT_EPSILON) { result.has_hit = 0; return(result); }
        
        result.has_hit = 1; 
        result.t = t;
        result.position = RayAt(ray, result.t);
        result.normal = Normalize(result.position - sphere.center);
        return(result);
    }
}

HitResult RayIntersectTriangle(Ray ray, Triangle triangle)
{
    HitResult result;
    vec3 AB = triangle.b - triangle.a;
    vec3 AC = triangle.c - triangle.a;
    vec3 dir_cross_AC = CrossProduct(ray.direction, AC);
    f32 determinant = DotProduct(AB, dir_cross_AC);
    if ( NearZero(determinant) ) { result.has_hit = 0; return(result); }
    
    f32 inverse_determinant = 1.0f / determinant;
    vec3 ray_from_a = ray.origin - triangle.a;
    f32 u = DotProduct(ray_from_a, dir_cross_AC) * inverse_determinant;
    if ( u < 0.0f || u > 1.0f ) { result.has_hit = 0; return(result); }

    vec3 ray_from_a_cross_ab = CrossProduct(ray_from_a, AB);
    f32 v = DotProduct(ray.direction, ray_from_a_cross_ab) * inverse_determinant;
    if ( v < 0.0f || (u + v) > 1.0f ) { result.has_hit = 0; return(result); }

    f32 t = DotProduct(AC, ray_from_a_cross_ab) * inverse_determinant;
    if ( t <= HIT_EPSILON ) { result.has_hit = 0; return(result); }
    result.has_hit = 1;
    result.t = t;
    result.position = RayAt(ray, result.t);
    result.normal = Normalize(CrossProduct(AB, AC));
    return(result);
}

HitResult RayIntersectBox(Ray ray, Box box)
{
    HitResult result;
    f32 t_min_x = (box.min_corner.x - ray.origin.x) / ray.direction.x;
    f32 t_max_x = (box.max_corner.x - ray.origin.x) / ray.direction.x;
    if ( t_min_x > t_max_x )
    {
        f32 tmp = t_min_x;
        t_min_x = t_max_x;
        t_max_x = tmp;
    }

    f32 t_min_y = (box.min_corner.y - ray.origin.y) / ray.direction.y;
    f32 t_max_y = (box.max_corner.y - ray.origin.y) / ray.direction.y;
    if ( t_min_y > t_max_y )
    {
        f32 tmp = t_min_y;
        t_min_y = t_max_y;
        t_max_y = tmp;
    }
    if ( (t_min_x > t_max_y) || (t_min_y > t_max_x) ) { result.has_hit = 0; return(result); }
    if ( t_min_y > t_min_x ) { t_min_x = t_min_y; }
    if ( t_max_y < t_max_x ) { t_max_x = t_max_y; }

    f32 t_min_z = (box.min_corner.z - ray.origin.z) / ray.direction.z;
    f32 t_max_z = (box.max_corner.z - ray.origin.z) / ray.direction.z;
    if ( t_min_z > t_max_z )
    {
        f32 tmp = t_min_z;
        t_min_z = t_max_z;
        t_max_z = tmp;
    }
    if ( (t_min_x > t_max_z) || (t_min_z > t_max_x) ) { result.has_hit = 0; return(result); }
    if ( t_min_z > t_min_x ) { t_min_x = t_min_z; }
    if ( t_max_z < t_max_x ) { t_max_x = t_max_z; }

    if (t_max_x < HIT_EPSILON ) { result.has_hit = 0; return(result); }
    result.has_hit = 1;
    result.t = t_min_x;
    result.position = RayAt(ray, t_min_x);
    return(result);
}

HitResult RayIntersectThing(Ray ray, HittableThing thing)
{
    HitResult result; result.has_hit = 0;
    switch ( thing.type )
    {
        case ( HittableType_Sphere ):
        {
            result = RayIntersectSphere(ray, thing.sphere);
        } break;
        case ( HittableType_Triangle ):
        {
            result = RayIntersectTriangle(ray, thing.triangle);
        } break;
        case ( HittableType_Box ):
        {
            result = RayIntersectBox(ray, thing.box);
        } break;

        default: { ASSERT(0, "invalid code path"); }
    }
    if(result.has_hit == 1) { result.material_idx = thing.material_idx; }
    return(result);
}

u32 ray_count[RayKind_Count];
HitResult RayIntersectWorld(Ray ray, SceneNode* world, u32 node_count, f32 closest_hit)
{
    ray_count[ray.kind]++;
    HitResult best_hit = {};
    for ( u32 idx = 0; idx < node_count; idx++ )
    {
        HitResult hit_bbox = RayIntersectBox(ray, world[idx].bounding_box);
        if ( hit_bbox.has_hit == 1 )
        {
            for ( u32 thing_idx = 0; thing_idx < world[idx].things_count; thing_idx++ )
            {
                HitResult hit_result = RayIntersectThing(ray, world[idx].things[thing_idx]);
                if(hit_result.has_hit && hit_result.t > HIT_EPSILON && hit_result.t < closest_hit)
                {
                    closest_hit = hit_result.t;
                    best_hit = hit_result;
                }
            }
        }
    }
    return(best_hit);
}

vec3 ShootRay(Ray ray, SceneNode* world, u32 node_count, u32 light_count, f32 closest_hit, u32 depth)
{
    if(depth <= 0) { return(black_color); }
    HitResult best_hit = RayIntersectWorld(ray, world, node_count, closest_hit);
    if(best_hit.has_hit)
    {
        switch ( materials[best_hit.material_idx].type )
        {
            case ( MaterialType_Diffuse ):
            {
                vec3 scatter_direction = best_hit.normal + RandomUnitVec3();
                if(NearZero(scatter_direction)) { scatter_direction = best_hit.normal; }
                
                vec3 hit_position = best_hit.position + OFFSET_EPSILON * best_hit.normal;
                vec3 surface_shade = black_color;
                for ( u32 light_idx = 0; light_idx < light_count; light_idx++ )
                {
                    vec3 light_position = lights[light_idx].position;
                    vec3 light_color = lights[light_idx].color;
                    vec3 light_position_minus_hit_position = light_position - hit_position;
                    f32 distance_from_light_squared = LengthSquared(light_position_minus_hit_position);
                    vec3 L = light_position_minus_hit_position / (std::sqrt(distance_from_light_squared));
                    Ray shadow_ray = { hit_position, L, RayKind_Shadow };
                    HitResult shadow_hit = RayIntersectWorld(shadow_ray, world, node_count, FLT_MAX);
                    b32 in_shadow = 0;
                    if ( shadow_hit.has_hit )
                    {
                        f32 distance_from_hit_squared = LengthSquared((shadow_hit.position + OFFSET_EPSILON * shadow_hit.normal) - hit_position);
                        if ( distance_from_hit_squared < distance_from_light_squared ) { in_shadow = 1; }
                    }
                    if ( !in_shadow )
                    {
                        vec3 nom = materials[best_hit.material_idx].albedo * light_color * MAXIMUM(0.0f, DotProduct(L, best_hit.normal));
                        f32 denom = 4.0f * PI32 * distance_from_light_squared;
                        surface_shade += nom / denom;
                    }
                }

                Ray scatter_ray = { hit_position, scatter_direction };
                surface_shade += 0.5f * materials[best_hit.material_idx].albedo * ShootRay(scatter_ray, world, node_count, light_count, FLT_MAX, depth - 1);
                return(surface_shade);
            } break;

            case ( MaterialType_Metal ):
            {
                vec3 reflected_direction = Normalize(Reflect(ray.direction, best_hit.normal) + materials[best_hit.material_idx].roughness * RandomUnitVec3());
                if(DotProduct(reflected_direction, best_hit.normal) <= 0) { return(black_color); }

                Ray reflected_ray = { best_hit.position + OFFSET_EPSILON * best_hit.normal, reflected_direction };
                vec3 surface_shade = materials[best_hit.material_idx].albedo * ShootRay(reflected_ray, world, node_count, light_count, FLT_MAX, depth - 1);
                return(surface_shade);
            } break;

            case ( MaterialType_Dielectric ):
            {
                f32 refraction_ratio = materials[best_hit.material_idx].refraction_index;
                ray.direction = Normalize(ray.direction);
                vec3 refracted_direction = Refract(ray.direction, best_hit.normal, refraction_ratio);
                Ray refracted_ray = { best_hit.position - OFFSET_EPSILON * best_hit.normal, refracted_direction };

                f32 cos_theta = MINIMUM(DotProduct(-ray.direction, best_hit.normal), 1.0f);
                f32 sin_theta = std::sqrt(1.0f - cos_theta*cos_theta);
                if(refraction_ratio * sin_theta > 1.0f)
                {
                    refracted_ray.origin = best_hit.position + OFFSET_EPSILON * best_hit.normal;
                    refracted_ray.direction = Reflect(ray.direction, best_hit.normal);
                }
                vec3 surface_shade = ShootRay(refracted_ray, world, node_count, light_count, FLT_MAX, depth - 1);
                return(surface_shade);
            } break;

            default: { ASSERT(0, "invalid code path"); }
        }
    }
    return(sky_color);
}

int main(void)
{
    u32 image_width = 1920;
    f32 aspect_ratio = 16.0f / 9.0f;
    u32 image_height = (u32)((f32)image_width / aspect_ratio);
    color *image_data = (color*)malloc(sizeof(color) * image_width * image_height);
    
    vec3 camera_center = { 0.0f, 0.0f, 0.0f };
    vec3 camera_direction = { 0.0f, 0.0f, -1.0f };

    f32 vertical_field_of_view_rad = RAD_FROM_DEG(90.0f);
    f32 viewport_height = 2.0f * std::tan(vertical_field_of_view_rad / 2.0f);
    f32 viewport_width = viewport_height * aspect_ratio;
    vec3 viewport_u = { viewport_width, 0.0f, 0.0f };
    vec3 viewport_v = { 0.0f, -viewport_height, 0.0f };
    vec3 viewport_upper_left = camera_center + camera_direction - viewport_u/2.0f - viewport_v/2.0f;

    vec3 pixel_delta_u = viewport_u / (f32)image_width;
    vec3 pixel_delta_v = viewport_v / (f32)image_height;
    vec3 pixel_upper_left = viewport_upper_left + 0.5f * (pixel_delta_u + pixel_delta_v);

    materials[0] = { MaterialType_Diffuse, {0.4f} };
    materials[1] = { MaterialType_Diffuse, black_color };
    materials[2] = { MaterialType_Diffuse, {1.0f, 0.0f, 0.0f} , 0.2f };
    materials[3] = { MaterialType_Diffuse, {0.95f, 0.35f, 0.25f}, 0.5f };
    materials[4] = { MaterialType_Diffuse, {0.2f, 0.2f, 0.9f}, 1.0f };
    materials[5] = { MaterialType_Diffuse, {0.5f, 0.6f, 0.95f}, 0.0f, 1.0f/1.33f };
    materials[6] = { MaterialType_Diffuse, {0.5f, 0.6f, 0.95f}, 0.0f, 1.33f };

    u32 light_count = 0;
    lights[light_count++] = { {0.0f, 3.0f, -1.0f}, {20.0f} };
    lights[light_count++] = { {0.0f, 0.0f, 1.0f}, {15.0f} };

    SceneNode *world = (SceneNode*)malloc(sizeof(SceneNode) * 8);
    u32 node_count = 0;
    world[node_count++] = MakeSceneNode(32);
    PushSphereToNode(&world[0], MakeSphere( { 0.0f, -100.5f, -1.0f }, 100.0f, 0));
    PushSphereToNode(&world[0], MakeSphere( { 2.0f, 0.0f, -1.5f }, 0.5f, 0));
    PushSphereToNode(&world[0], MakeSphere( { 0.0f, 0.0f, -1.0f }, 0.5f, 6));
    PushSphereToNode(&world[0], MakeSphere( { 0.0f, 0.0f, -1.0f }, 0.35f, 5));
    PushSphereToNode(&world[0], MakeSphere( { 0.75f, 0.25f, -0.5f }, 0.3f, 4));
    PushSphereToNode(&world[0], MakeSphere( { -1.2f, -0.2f, -1.0f }, 0.45f, 3));

    //TriangleMesh cow_mesh = MakeMeshFromFile("data/cow.obj");
    //SceneNode cow_node = MakeSceneNode(cow_mesh);
    //world[node_count++] = cow_node;

    for ( u32 y = 0; y < image_height; y++ )
    {
        if ( y % 20 == 0 ) { printf("rendering row: %d.\n", y); }
        for ( u32 x = 0; x < image_width; x++ )
        {
            vec3 pixel_color = vec3(0.0f); u32 sample_count = 32;
            for ( u32 sample_idx = 0; sample_idx < sample_count; sample_idx++ )
            {
                vec3 pixel_center = pixel_upper_left + (((f32)x + RandomFloat(-0.5f, 0.5f)) * pixel_delta_u) + (((f32)y + RandomFloat(-0.5f, 0.5f)) * pixel_delta_v);
                Ray ray = { camera_center, Normalize(pixel_center - camera_center)};
                u32 max_depth = 8;
                vec3 surface_color = ShootRay(ray, world, node_count, light_count, FLT_MAX, max_depth);
                pixel_color += surface_color;
            }
            pixel_color /= (f32)sample_count;
            image_data[y * image_width + x] = Color(GammaFromLinear(pixel_color));
        }
    }
    i32 ok = stbi_write_png("output/img.png", image_width, image_height, 4, (u8*)image_data, image_width * 4);
    ASSERT(ok, "stbi_write_png failed.");
    printf("Total count of primary rays: %d. Total count of shadow rays: %d.\n", ray_count[RayKind_Primary], ray_count[RayKind_Shadow]);

    return(0);
}