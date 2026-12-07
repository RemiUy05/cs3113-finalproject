#version 330

uniform sampler2D texture0;
uniform vec2 lightPosition;
uniform int  isNight; // 1 = night (only a circle of light around the player), 0 = day

in vec2 fragTexCoord;
in vec2 fragPosition;

out vec4 finalColor;

// Adjustable attenuation parameters
const float LINEAR_TERM    = 0.00003; // linear term
const float QUADRATIC_TERM = 0.00003; // quadratic term

const float MIN_BRIGHTNESS = 0.05; // avoid total darkness

float attenuate(float distance, float linearTerm, float quadraticTerm)
{
    float attenuation = 1.0 / (1.0 +
                               linearTerm * distance +
                               quadraticTerm * distance * distance);

    return max(attenuation, MIN_BRIGHTNESS);
}

void main()
{
    float distance   = distance(lightPosition, fragPosition);
    float brightness = attenuate(distance, LINEAR_TERM, QUADRATIC_TERM);

    // in the daytime everything is fully lit
    if (isNight == 0) brightness = 1.0;

    vec4 color = texture(texture0, fragTexCoord);

    // at night everything also gets a slightly blue tint
    vec3 tint = vec3(1.0, 1.0, 1.0);
    if (isNight == 1) tint = vec3(0.7, 0.82, 1.25);

    finalColor = vec4(color.rgb * brightness * tint, color.a);
}
