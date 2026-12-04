#version 330 core
in vec3 vNormal;
in vec3 vColor;
out vec4 FragColor;
uniform float uAlpha = 1.0;

void main() {
    vec3 lightDir = normalize(vec3(0.4, 1.0, 0.6));
    float diffuse = max(dot(normalize(vNormal), lightDir), 0.0);
    float light   = 0.3 + 0.7 * diffuse;   // ambient + diffuse
    FragColor = vec4(vColor * light, uAlpha);
}