#version 330 core 

in vec3 frag_pos;
in vec2 texture_coord;
in vec3 normal;

out vec4 frag_color;

uniform vec3 camera_pos;
uniform vec3 planet_pos;

uniform vec3 light_pos;
uniform vec3 light_color;
uniform sampler2D a_texture;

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

    float red = in_scatter(start_pos, direction, ray_length, 10, red_rayleigh);
    float green = in_scatter(start_pos, direction, ray_length, 10, green_rayleigh);
    float blue = in_scatter(start_pos, direction, ray_length, 10, blue_rayleigh);
    float p = 0.75 * (1 + cos_theta * cos_theta);

    float red_transmittance = out_scatter(start_pos, direction, ray_length, 5, red_rayleigh);
    float green_transmittance = out_scatter(start_pos, direction, ray_length, 5, green_rayleigh);
    float blue_transmittance = out_scatter(start_pos, direction, ray_length, 5, blue_rayleigh);

    frag_color = p * vec4(red, green, blue, 1.0);

    float ambient_strength = 0.2;
	vec3 ambient = ambient_strength * light_color;

	vec3 norm = normalize(normal);
	vec3 light_dir = normalize(light_pos - frag_pos);

	float diff = max(dot(norm, light_dir), 0.0);
	vec3 diffuse = diff * light_color;

	frag_color += vec4(ambient + diffuse, 1.0) * texture(a_texture, texture_coord);
}