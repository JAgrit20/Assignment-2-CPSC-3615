#version 150

// Question: "In the vertex shader, compute and pass the following:"
in vec4 vPosition;
in vec3 vNormal;

uniform mat4 uModelView;
uniform mat4 uProjection;
uniform mat3 uNormalMatrix;
uniform vec4 uLightPos;

// Question: "vNormal: the normal vector in camera/eye coordinates" (fN)
out vec3 fN;
out vec3 fE;
// Question: "vLightPos: the position of the light in camera/eye coordinates" (Used to compute fL)
out vec3 fL;

void main()
{
    // Question: "vPosition: the position of the vertex in camera/eye coordinates (vec3)"
    // Transform vertex position into eye coordinates
    vec3 pos = (uModelView * vPosition).xyz;
    
    // Question: "vNormal: the normal vector in camera/eye coordinates"
    // Transform vertex normal into eye coordinates
    fN = uNormalMatrix * vNormal;
    
    // Vector to eye (camera is at origin)
    fE = -pos;
    
    // Vector to light
    if(uLightPos.w == 0.0) {
        // Directional light
        fL = uLightPos.xyz; 
    } else {
        // Point light
        fL = uLightPos.xyz - pos;
    }

    // Question: "gl_Position: the position of the vertex in clip coordinates"
    gl_Position = uProjection * uModelView * vPosition;
}
