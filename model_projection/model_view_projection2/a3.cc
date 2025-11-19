// Assignment 3

#include <Angel.h>
#include <cmath>

//----------------------------------------------------------------------------

////////////////////// a1.cc (Modified Globals) /////////////////////
GLfloat theta_x = 0.0, theta_y = 0.0, theta_z = 0.0;
vec4 pos(0.0, 0.0, 0.0, 0.0);  // position of model
vec3 scale(1.0, 1.0, 1.0);     // scaling factors

GLint modelViewLoc, projLoc, normalMatrixLoc;
GLint lightPosLoc;
GLint ambientProductLoc, diffuseProductLoc, specularProductLoc, shininessLoc;
GLint lightTypeLoc, spotDirLoc, spotCutoffLoc, spotExponentLoc;

// Projection mode flag
bool isOrtho = true;
//////////////////////////////////////////////////////////////////////

// Question: "Introduce and experiment with different types of light sources... Ambient, Point, Spotlight, Distant (directional) light"
// Light control
enum LightMode { POINT_LIGHT = 0, DIRECTIONAL_LIGHT = 1, SPOT_LIGHT = 2 };
int currentLightMode = POINT_LIGHT;
const char* lightModeLabels[] = { "Point", "Directional", "Spotlight" };

const int NUMPOINTS = 18;

// Question: "Use RGB vectors to represent light intensities... Ia, Id, Is... The light position (for a point light) can be (1,2,3)."
// Light properties
vec4 light_ambient( 0.2, 0.2, 0.2, 1.0 );
vec4 light_diffuse( 1.0, 1.0, 1.0, 1.0 );
vec4 light_specular( 1.0, 1.0, 1.0, 1.0 );
vec4 light_position( 1.0, 2.0, 3.0, 1.0 ); // Point/Spot light by default (w=1)
vec4 light_direction( 0.0, 0.0, -1.0, 0.0 ); // Directional light (w=0)
vec4 spotlight_direction( -0.5, -0.5, -1.0, 0.0 ); // Spotlight aiming toward origin
float spotlight_cutoff_degrees = 20.0f;  // Cone angle
float spotlight_exponent = 25.0f;        // Controls falloff inside cone

// Material properties (defaults)
vec4 material_ambient( 1.0, 1.0, 1.0, 1.0 );
vec4 material_diffuse( 1.0, 1.0, 1.0, 1.0 );
vec4 material_specular( 1.0, 1.0, 1.0, 1.0 );
float  material_shininess = 100.0;

void init()
{
    ////////////////////// a1.cc (Geometry) //////////////////////
    vec4 points[NUMPOINTS] = {
        vec4(-1.0, -1.0, 0.0, 1.0),
        vec4( 1.0,  1.0, 0.0, 1.0),
        vec4(-1.0,  1.0, 0.0, 1.0),

        vec4(-1.0, -1.0, 0.0, 1.0),
        vec4( 1.0, -1.0, 0.0, 1.0),
        vec4( 1.0,  1.0, 0.0, 1.0),

        vec4(-1.0, -1.0, 0.0, 1.0),
        vec4( 1.0, -1.0, 0.0, 1.0),
        vec4( 0.0,  0.0, 1.0, 1.0),  // apex vertex (Top)

        vec4( 1.0, -1.0, 0.0, 1.0),
        vec4( 1.0,  1.0, 0.0, 1.0),
        vec4( 0.0,  0.0, 1.0, 1.0),  // apex vertex (Top)

        vec4( 1.0,  1.0, 0.0, 1.0),
        vec4(-1.0,  1.0, 0.0, 1.0),
        vec4( 0.0,  0.0, 1.0, 1.0),  // apex vertex (Top)

        vec4(-1.0,  1.0, 0.0, 1.0),
        vec4(-1.0, -1.0, 0.0, 1.0),
        vec4( 0.0,  0.0, 1.0, 1.0),  // apex vertex (Top)
    };
    //////////////////////////////////////////////////////////////

    // Question: "For each face, compute the normalized normal vector so that it points outward. This will be used for lighting computations."
    // Calculate Normals
    vec3 normals[NUMPOINTS];
    
    // Base normals (down)
    for(int i=0; i<6; i++) normals[i] = vec3(0.0, 0.0, -1.0);
    
    // Side 1 Normal: (0, -2, 2) -> normalized
    vec3 n1 = normalize(vec3(0.0, -2.0, 2.0));
    normals[6] = n1; normals[7] = n1; normals[8] = n1;
    
    // Side 2 Normal: (2, 0, 2) -> normalized
    vec3 n2 = normalize(vec3(2.0, 0.0, 2.0));
    normals[9] = n2; normals[10] = n2; normals[11] = n2;
    
    // Side 3 Normal: (0, 2, 2) -> normalized
    vec3 n3 = normalize(vec3(0.0, 2.0, 2.0));
    normals[12] = n3; normals[13] = n3; normals[14] = n3;
    
    // Side 4 Normal: (-2, 0, 2) -> normalized
    vec3 n4 = normalize(vec3(-2.0, 0.0, 2.0));
    normals[15] = n4; normals[16] = n4; normals[17] = n4;

    // Create a vertex array object
    GLuint vao;
    glGenVertexArrays( 1, &vao );
    glBindVertexArray( vao );

    // Create and initialize a buffer object
    GLuint buffer;
    glGenBuffers( 1, &buffer );
    glBindBuffer( GL_ARRAY_BUFFER, buffer );
    glBufferData( GL_ARRAY_BUFFER, sizeof(points) + sizeof(normals),
                  NULL, GL_STATIC_DRAW );
    glBufferSubData( GL_ARRAY_BUFFER, 0, sizeof(points), points );
    glBufferSubData( GL_ARRAY_BUFFER, sizeof(points), sizeof(normals), normals );
    
    // Load shaders and use the resulting shader program
    ////////////////////// a1.cc (Shader Init - Modified) //////////////////////
    GLuint program = InitShader( "vshader3.glsl", "fshader3.glsl" );
    glUseProgram( program );
    ////////////////////////////////////////////////////////////////////////////
    
    // Initialize the vertex position attribute from the vertex shader
    GLuint vPos = glGetAttribLocation( program, "vPosition" );
    glEnableVertexAttribArray( vPos );
    glVertexAttribPointer( vPos, 4, GL_FLOAT, GL_FALSE, 0,
             BUFFER_OFFSET(0) );

    // Initialize the vertex normal attribute from the vertex shader
    // Question: "vNormal: the normal vector in camera/eye coordinates" (passed here to vertex shader)
    GLuint vNorm = glGetAttribLocation( program, "vNormal" );
    glEnableVertexAttribArray( vNorm );
    glVertexAttribPointer( vNorm, 3, GL_FLOAT, GL_FALSE, 0,
             BUFFER_OFFSET(sizeof(points)) );

    // Get Uniform Locations
    modelViewLoc  = glGetUniformLocation(program, "uModelView");
    projLoc       = glGetUniformLocation(program, "uProjection");
    normalMatrixLoc = glGetUniformLocation(program, "uNormalMatrix");
    
    lightPosLoc = glGetUniformLocation(program, "uLightPos");
    
    ambientProductLoc = glGetUniformLocation(program, "uAmbientProduct");
    diffuseProductLoc = glGetUniformLocation(program, "uDiffuseProduct");
    specularProductLoc = glGetUniformLocation(program, "uSpecularProduct");
    shininessLoc = glGetUniformLocation(program, "uShininess");
    lightTypeLoc = glGetUniformLocation(program, "uLightType");
    spotDirLoc = glGetUniformLocation(program, "uSpotDir");
    spotCutoffLoc = glGetUniformLocation(program, "uSpotCosCutoff");
    spotExponentLoc = glGetUniformLocation(program, "uSpotExponent");
    
    ////////////////////// a1.cc (GL Setup) //////////////////////
    glClearColor( 0.0, 0.0, 0.0, 1.0 ); // black background
    glEnable(GL_DEPTH_TEST);
    glClearDepth(1.0);
    glDepthFunc(GL_LESS);
    //////////////////////////////////////////////////////////////
}

//----------------------------------------------------------------------------

// Question: "For simplicity, the material reflection constants ka, kd, and ks can be the colour vectors from previous assignments."
void setMaterial(vec4 color) {
    material_ambient = color * 0.2; // Some ambient reflection based on color
    material_diffuse = color;
    material_specular = vec4(1.0, 1.0, 1.0, 1.0); // White specular highlights
    
    glUniform4fv( ambientProductLoc, 1, light_ambient * material_ambient );
    glUniform4fv( diffuseProductLoc, 1, light_diffuse * material_diffuse );
    glUniform4fv( specularProductLoc, 1, light_specular * material_specular );
    glUniform1f( shininessLoc, material_shininess );
}

void display( void )
{
    // Clear color and depth buffer
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    ////////////////////// a1.cc (Matrix Logic) //////////////////////
    mat4 rotate = RotateX(theta_x)
                  * RotateY(theta_y)
                  * RotateZ(theta_z);
    mat4 model  = Translate(pos) * rotate * Scale(scale);
    
    vec4 eye(-1,-1,2,1);
    vec4 at(0,0,0,1);
    vec4 up(0,0,1,0);
    mat4 view = LookAt(eye, at, up);
    
    mat4 proj;
    if (isOrtho)
        proj = Ortho(-2, 2, -2, 2, -10, 100); // Adjusted for better view
    else
        proj = Perspective(45.0, 1.0, 0.1, 100.0);
    //////////////////////////////////////////////////////////////////
    
    mat4 modelview = view * model;
    
    // Question: "Also compute the Normal matrix whenever display() is called. The normal matrix should transform the normal vector into camera/eye coordinates."
    // Compute Normal Matrix (Inverse Transpose of Upper 3x3 of ModelView)
    mat3 normal_matrix = Normal(modelview);
    
    glUniformMatrix4fv(modelViewLoc, 1, GL_TRUE, modelview);
    glUniformMatrix4fv(projLoc, 1, GL_TRUE, proj);
    glUniformMatrix3fv(normalMatrixLoc, 1, GL_TRUE, normal_matrix);
    
    // Question: "Introduce and experiment with different types of light sources... Point light... Distant (directional) light ... Spotlight"
    // Set Light Position / Direction in Eye Coordinates based on selected light type.
    vec4 lightPosEye;
    if(currentLightMode == DIRECTIONAL_LIGHT) {
        // Directional light direction is a vector, so w = 0. Transform with view matrix.
        lightPosEye = view * light_direction;
        lightPosEye.w = 0.0;
    } else {
        lightPosEye = view * light_position; // Point and Spot lights originate from same position
        lightPosEye.w = 1.0;
    }

    vec4 spotDirEye4 = view * spotlight_direction;
    vec3 spotDirEye = normalize(vec3(spotDirEye4.x, spotDirEye4.y, spotDirEye4.z));

    // Question: "vLightPos: the position of the light in camera/eye coordinates (vec3)" (Passed as uniform here)
    glUniform4fv(lightPosLoc, 1, lightPosEye);
    glUniform1i(lightTypeLoc, currentLightMode);
    glUniform3fv(spotDirLoc, 1, spotDirEye);
    glUniform1f(spotCutoffLoc, cosf(DegreesToRadians * spotlight_cutoff_degrees));
    glUniform1f(spotExponentLoc, spotlight_exponent);
    
    // Draw Base (Red)
    setMaterial(vec4(1.0, 0.0, 0.0, 1.0));
    glDrawArrays(GL_TRIANGLES, 0, 6);
    
    // Side 1 (Green)
    setMaterial(vec4(0.0, 1.0, 0.0, 1.0));
    glDrawArrays(GL_TRIANGLES, 6, 3);
    
    // Side 2 (Blue)
    setMaterial(vec4(0.0, 0.0, 1.0, 1.0));
    glDrawArrays(GL_TRIANGLES, 9, 3);
    
    // Side 3 (Yellow)
    setMaterial(vec4(1.0, 1.0, 0.0, 1.0)); 
    glDrawArrays(GL_TRIANGLES, 12, 3);
    
    // Side 4 (Cyan)
    setMaterial(vec4(0.0, 1.0, 1.0, 1.0));
    glDrawArrays(GL_TRIANGLES, 15, 3);
    
    glutSwapBuffers();
}

//----------------------------------------------------------------------------

void keyboard( unsigned char key, int x, int y )
{
    ////////////////////// a1.cc (Keyboard Logic - Extended) //////////////////////
    switch ( key ) {
    case 033:
        exit( EXIT_SUCCESS );
        break;
    case 'w': 
        scale *= 1.05;
        break;
    case 's': 
        scale *= 1.0 / 1.05;
        break;
    case 'x':
        theta_x += 2.5;
        break;
    case 'y':
        theta_y += 2.5;
        break;
    case 'z':
        theta_z += 2.5;
        break;
    case 'p': // Toggle Projection
        isOrtho = !isOrtho;
        break;
    ///////////////////////////////////////////////////////////////////////////////
    case 'l': // Question: "Introduce and experiment with different types of light sources... Ambient, Point, Spotlight, Directional"
        currentLightMode = (currentLightMode + 1) % 3;
        printf("Light Mode: %s\n", lightModeLabels[currentLightMode]);
        break;
    }
    glutPostRedisplay();
}

////////////////////// a1.cc (Special Keys) //////////////////////
void arrow(int key, int x, int y)
{
    switch ( key ) {
    case GLUT_KEY_LEFT:
        pos -= vec4(0.05, 0, 0, 0);
        break;
    case GLUT_KEY_RIGHT:
        pos += vec4(0.05, 0, 0, 0);
        break;
    case GLUT_KEY_UP:
        pos += vec4(0, 0, 0.05, 0);
        break;
    case GLUT_KEY_DOWN:
        pos -= vec4(0, 0, 0.05, 0);
        break;
    }
    glutPostRedisplay();
}
//////////////////////////////////////////////////////////////////

    //----------------------------------------------------------------------------

    int main( int argc, char **argv )
    {
        ////////////////////// a1.cc (Main Function) //////////////////////
        glutInit( &argc, argv );
        glutInitDisplayMode( GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH );
        glutInitWindowSize( 512, 512 );

        glutInitContextVersion( 3, 2 );
        glutInitContextProfile( GLUT_CORE_PROFILE );

        glutCreateWindow( " 3: Pyramid with Lighting" );

        glewInit();

        init();

        glutDisplayFunc( display );
        glutKeyboardFunc( keyboard );
        glutSpecialFunc(arrow);

        glutMainLoop();
        return 0;
        //////////////////////////////////////////////////////////////////
    }
