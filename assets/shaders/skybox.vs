#version 330

in vec3 vertexPosition;

uniform mat4 matView;
uniform mat4 matProjection;

out vec3 fragPosition;

void main() {
    fragPosition = vertexPosition;

    // Remove camera translation
    mat4 view = mat4(mat3(matView)); //apparently makes the sky look far away? idfk thanks chat

    gl_Position = matProjection * view
                  * vec4(vertexPosition, 1.0);
}