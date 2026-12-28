#version 330 core 

in vec3 frag_pos;

out vec4 frag_color;

uniform vec3 camera_pos;
uniform vec3 planet_pos;

uniform vec3 light_pos;

uniform float planet_radius;
uniform float atmosphere_height;
uniform float rayleigh;

#include "shaders/common/scattering.glsl"

void main() {
    frag_color = vec4(0.0);

    float red_rayleigh = rayleigh * (1 / pow(red, 4));
    float green_rayleigh = rayleigh * (1 / pow(green, 4));
    float blue_rayleigh = rayleigh * (1 / pow(blue, 4));

    vec3 direction = normalize(frag_pos - camera_pos);
    vec3 light_direction = normalize(light_pos - camera_pos);
    float cos_theta = dot(direction, light_direction);

    vec3 start_pos;
    vec3 end_pos;
    float ray_length;

    if (!get_planet_intersections(camera_pos, direction, start_pos, end_pos, ray_length)) {
        discard;
    }

    float t0, t1, l;
    vec3 i0, i1;
    if (get_sphere_intersection(camera_pos, direction, planet_pos, planet_radius, t0, t1, i0, i1, l) && t0 > 0.0) {
        discard;
    }

    float red = in_scatter(start_pos, direction, ray_length, 10, red_rayleigh);
    float green = in_scatter(start_pos, direction, ray_length, 10, green_rayleigh);
    float blue = in_scatter(start_pos, direction, ray_length, 10, blue_rayleigh);
    float p = 0.75 * (1 + cos_theta * cos_theta);

    frag_color = p * vec4(red, green, blue, 1.0);
    //frag_color.w = p * max(max(red, green), blue) * ray_length;
    if (distance(camera_pos, planet_pos) >= planet_radius + atmosphere_height)
        frag_color.w = max(max(frag_color.x, frag_color.y), frag_color.z);
}
