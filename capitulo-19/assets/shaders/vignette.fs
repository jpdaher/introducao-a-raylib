#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
uniform vec4 colDiffuse;
out vec4 finalColor;
void main()
{
    vec4 color = texture(texture0, fragTexCoord)*colDiffuse*fragColor;
    vec2 centered = (fragTexCoord - vec2(0.5))*vec2(1.333333, 1.0);
    float shade = 1.0 - 0.65*smoothstep(0.20, 0.75, length(centered));
    finalColor = vec4(color.rgb*shade, color.a);
}
