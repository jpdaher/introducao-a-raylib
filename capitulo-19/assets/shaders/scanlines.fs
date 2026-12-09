#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

uniform sampler2D texture0;
uniform vec4 colDiffuse;

out vec4 finalColor;

const float renderWidth = 640;
const float renderHeight = 480;
float offset = 0.0;

uniform float time;

void main()
{
    float frequency = renderHeight/3.0;

    float globalPos = (fragTexCoord.y + offset)*frequency;
    float wavePos = cos((fract(globalPos) - 0.5)*3.14);

    vec4 texelColor = texture(texture0, fragTexCoord);

    finalColor = vec4(texelColor.rgb*(0.85 + 0.15*wavePos), texelColor.a);
    finalColor.a = texelColor.a;
}
