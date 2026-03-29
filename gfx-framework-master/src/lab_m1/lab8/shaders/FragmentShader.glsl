#version 330

// Input
in vec3 world_position;
in vec3 world_normal;

// Uniforms for light properties
uniform vec3 light_direction;
uniform vec3 light_position[2];
uniform vec3 eye_position;

uniform float material_kd;
uniform float material_ks;
uniform int material_shininess;
uniform float cut_off;
uniform bool is_spot;

// TODO(student): Declare any other uniforms

uniform vec3 object_color;

// Output
layout(location = 0) out vec4 out_color;

vec3 point_light_contribution(vec3 light_pos);

void main()
{
    // TODO(student): Define ambient, diffuse and specular light components
    
    vec3 total = point_light_contribution(light_position[0]) + point_light_contribution(light_position[1]);
    out_color = vec4(object_color * total, 1.0);

   

}

vec3 point_light_contribution(vec3 light_pos)
{
    vec3 light_color = vec3(1, 1, 1);

	vec3 L = normalize( light_pos - world_position );

    vec3 V = normalize( eye_position - world_position );

    vec3 N = normalize(world_normal);

    vec3 R = reflect (-L, world_normal);

    vec3 ambient_light = 0.25 * material_kd * light_color;

    vec3 diffuse_light = material_kd * light_color * max(dot(world_normal,L), 0);

    vec3 specular_light = vec3(0);

    // It's important to distinguish between "reflection model" and
    // "shading method". In this shader, we are experimenting with the Phong
    // (1975) and Blinn-Phong (1977) reflection models, and we are using the
    // Phong (1975) shading method. Don't mix them up!

    if (dot(world_normal,L) > 0)
    {
        specular_light = material_ks * light_color * pow(max(dot(V, R), 0), material_shininess);
    }

    // TODO(student): If (and only if) the light is a spotlight, we need to do
    // some additional things.

    if (is_spot)
    {
        float spot_light = dot(-L, light_direction);
        float spot_light_limit = cos(cut_off);

        if (spot_light > cos(cut_off)) {
            float linear_att = (spot_light - spot_light_limit) / (1.0f - spot_light_limit);
            float light_att_factor = pow(linear_att, 2);
            specular_light *= light_att_factor;
            diffuse_light *= light_att_factor;
        } else {
            specular_light = vec3(0);
            diffuse_light = vec3(0);
        }
    }

    // TODO(student): Compute the total light. You can just add the components
    // together, but if you're feeling extra fancy, you can add individual
    // colors to the light components. To do that, pick some vec3 colors that
    // you like, and multiply them with the respective light components.
    float at = 1 / pow((length(light_pos - world_position)), 2);
    vec3 light_total = ambient_light + at * (diffuse_light + specular_light);
    // TODO(student): Write pixel out color
    

    return light_total;
}