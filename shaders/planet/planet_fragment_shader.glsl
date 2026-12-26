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

float h0 = 0.25;

//float rayleigh = 4.1e10;
float rayleigh = 5.0e11;

float blue = 450.0;
float green = 550.0;
float red = 650.0;

float red_reflectivity = 0.3;
float green_reflectivity = 0.3;
float blue_reflectivity = 0.3;

bool get_sphere_intersection(vec3 line_origin, vec3 line_direction, vec3 sphere_centre, float sphere_radius,
    out float t0, out float t1, out vec3 intersection_0, out vec3 intersection_1, out float line_length)
{
    vec3 sphere_to_camera = line_origin - sphere_centre;

    float a = dot(line_direction, line_direction);
    float b = 2 * dot(sphere_to_camera, line_direction);
    float c = dot(sphere_to_camera, sphere_to_camera) - sphere_radius * sphere_radius;

    if (a == 0) {
        return false;
    }

    float discriminant = b * b - 4 * a * c;

    if (discriminant < 0) {
        return false;
    }

    t0 = (-b - sqrt(discriminant)) / (2 * a);
    t1 = (-b + sqrt(discriminant)) / (2 * a);

    intersection_0 = line_origin + t0 * line_direction;
    intersection_1 = line_origin + t1 * line_direction;
    line_length = length(intersection_1 - intersection_0);

    return true;
}

bool get_planet_intersections(vec3 line_origin, vec3 line_direction,
    out vec3 intersection_0, out vec3 intersection_1, out float line_length)
{
    float atmosphere_t0, atmosphere_t1, atmosphere_length;
    vec3 atmosphere_intersection_0, atmosphere_intersection_1;

    float t0, t1;

    if (!get_sphere_intersection(line_origin, line_direction, planet_pos, planet_radius + atmosphere_height,
        atmosphere_t0, atmosphere_t1, atmosphere_intersection_0, atmosphere_intersection_1, atmosphere_length))
    {
        // The ray never enters the atmosphere;
        return false;
    }
    if (atmosphere_t1 < 0) {
        // The atmosphere is in the -ve direction of the ray
        return false;
    }
    
    float planet_t0, planet_t1, planet_length;
    vec3 planet_intersection_0, planet_intersection_1;
    if (get_sphere_intersection(line_origin, line_direction, planet_pos, planet_radius,
        planet_t0, planet_t1, planet_intersection_0, planet_intersection_1, planet_length))
    {
        if (planet_t0 < 0.0 && planet_t1 > 0.0) {
            // The ray origin is inside the planet
            return false;
        }

        if (planet_t0 > 0) {
            t1 = min(atmosphere_t1, planet_t0);
        }
        else {
            t1 = atmosphere_t1;
        }
    }
    else {
        t1 = max(atmosphere_t1, 0.0);    
    }
    t0 = max(atmosphere_t0, 0.0);

    if (t0 >= t1) {
        return false;
    }
        
    intersection_0 = line_origin + t0 * line_direction;
    intersection_1 = line_origin + t1 * line_direction;
    line_length = length(intersection_1 - intersection_0);
    return true;
}

float out_scatter(vec3 start_pos, vec3 direction, float len, int samples, float scatter_constant) {
    float step_size = len / float(samples);
    float integral = 0;
    for (int i = 0; i < samples; i++) {
        vec3 sample_pos = start_pos + (direction * step_size * (float(i) + 0.5));
        float height_above_planet = max(0.0, length(sample_pos - planet_pos) - planet_radius);
        integral += exp(-height_above_planet / (atmosphere_height * h0)) * step_size;
    }
    return integral * scatter_constant;
}

float in_scatter(vec3 start_pos, vec3 direction, float len, int samples, float scatter_constant) {
    float step_size = len / float(samples);
    float integral = 0;
    for (int i = 0; i < samples; i++) {
        vec3 sample_pos = start_pos + (direction * step_size * (float(i) + 0.5));
        float height_above_planet = length(sample_pos - planet_pos) - planet_radius;
        if (height_above_planet < 0)
            break;
        
        vec3 sub_start_pos;
        vec3 sub_end_pos;
        float ray_length;

        float out_scatter_to_camera = 0.0;
        float out_scatter_to_sun = 0.0;

        vec3 planet_intersection_0, planet_intersection_1;
        float planet_t0, planet_t1;
        float length_in_planet;

        vec3 to_sun = normalize(light_pos - sample_pos);
        bool planet_occludes_sun = get_sphere_intersection(sample_pos, to_sun, planet_pos, planet_radius,
            planet_t0, planet_t1, planet_intersection_0, planet_intersection_1, length_in_planet)
            && planet_t0 >= 0;

        if (get_planet_intersections(sample_pos, to_sun, sub_start_pos, sub_end_pos, ray_length)) {
            out_scatter_to_sun = out_scatter(sub_start_pos, to_sun, ray_length, 5, scatter_constant);
        }

        vec3 to_sample = normalize(camera_pos - sample_pos);
        if (get_planet_intersections(sample_pos, to_sample, sub_start_pos, sub_end_pos, ray_length)) {
            out_scatter_to_camera = out_scatter(sub_start_pos, to_sample, ray_length, 5, scatter_constant);
        }

        if (!planet_occludes_sun) {
            integral += exp(-height_above_planet / (h0 * atmosphere_height))
                * exp(-out_scatter_to_sun - out_scatter_to_camera) * step_size;
        }
    }
    return integral * scatter_constant;
}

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