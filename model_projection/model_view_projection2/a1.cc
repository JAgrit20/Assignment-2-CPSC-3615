// Updated assignment 01 for
// incorporating model, view and projection (orthogonal and perspective)
// spinning Pyramid

#include <Angel.h>

//----------------------------------------------------------------------------

GLfloat theta_x = 0.0, theta_y = 0.0, theta_z = 0.0;
vec4 pos(0.0, 0.0, 0.0, 0.0);  // position of model
vec3 scale(1.0, 1.0, 1.0);     // scaling factors
GLint faceColourLoc, modelViewLoc, projLoc;
GLint thetaLoc;

// NEW: projection mode flag
bool isOrtho = true;

const int NUMPOINTS = 18;

void init()
{
  vec4 points[NUMPOINTS] = {
    
    // base square: two triangles
    vec4(-1.0, -1.0, 0.0, 1.0),
    vec4( 1.0,  1.0, 0.0, 1.0),
    vec4(-1.0,  1.0, 0.0, 1.0),

    vec4(-1.0, -1.0, 0.0, 1.0),
    vec4( 1.0, -1.0, 0.0, 1.0),
    vec4( 1.0,  1.0, 0.0, 1.0),

    
    // four sides as four triangles
    // Side 1
    vec4(-1.0, -1.0, 0.0, 1.0),
    vec4( 1.0, -1.0, 0.0, 1.0),
    vec4( 0.0,  0.0, 1.0, 1.0),  // apex vertex (Top)

    // Side 2
    vec4( 1.0, -1.0, 0.0, 1.0),
    vec4( 1.0,  1.0, 0.0, 1.0),
    vec4( 0.0,  0.0, 1.0, 1.0),  // apex vertex (Top)

    // Side 3
    vec4( 1.0,  1.0, 0.0, 1.0),
    vec4(-1.0,  1.0, 0.0, 1.0),
    vec4( 0.0,  0.0, 1.0, 1.0),  // apex vertex (Top)

    // Side 4
    vec4(-1.0,  1.0, 0.0, 1.0),
    vec4(-1.0, -1.0, 0.0, 1.0),
    vec4( 0.0,  0.0, 1.0, 1.0),  // apex vertex (Top)
  };

  // Create a vertex array object
  GLuint vao;
  glGenVertexArrays( 1, &vao );
  glBindVertexArray( vao );

  // Create and initialize a buffer object
  GLuint buffer;
  glGenBuffers( 1, &buffer );
  glBindBuffer( GL_ARRAY_BUFFER, buffer );
  glBufferData( GL_ARRAY_BUFFER, sizeof(points), points, GL_STATIC_DRAW );
  
  // Load shaders and use the resulting shader program
  GLuint program = InitShader( "vshader.glsl", "fshader.glsl" );
  glUseProgram( program );
  
  faceColourLoc = glGetUniformLocation(program,"uFaceColour");
  modelViewLoc  = glGetUniformLocation(program,"uModelView");
  projLoc       = glGetUniformLocation(program,"uProjection");

  // Initialize the vertex position attribute from the vertex shader
  GLuint loc = glGetAttribLocation( program, "vPosition" );
  glEnableVertexAttribArray( loc );
  glVertexAttribPointer( loc, 4, GL_FLOAT, GL_FALSE, 0,
			 BUFFER_OFFSET(0) );

  thetaLoc = glGetUniformLocation(program, "uTheta");
  
  glClearColor( 0.0, 0.0, 0.0, 1.0 ); // black background
  // Enable depth testing
  glEnable(GL_DEPTH_TEST);
  glClearDepth(1.0);
  glDepthFunc(GL_LESS);
}

//----------------------------------------------------------------------------

void display( void )
{
  // Clear color and depth buffer
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  
  mat4 rotate = RotateX(theta_x)
                  * RotateY(theta_y)
                  * RotateZ(theta_z);
  mat4 model  = Translate(pos) * rotate * Scale(scale);
  
  vec4 eye(-1,-1,2,1);
  vec4 at(0,0,0,1);
  vec4 up(0,0,1,0);
  mat4 view = LookAt(eye, at, up);
  
  // CHANGED: toggle between orthographic and perspective
  mat4 proj;
  if (isOrtho)
      proj = Ortho(-1, 1, -1, 1, -1, 100);
  else
      proj = Perspective(45.0, 1.0, 0.1, 100.0);
  
  mat4 modelview = view * model;
  glUniformMatrix4fv(modelViewLoc,1,GL_TRUE,modelview);
  glUniformMatrix4fv(projLoc,1,GL_TRUE,proj);
  //vec4 faceColour = vec4(0.5,0.5,0.5,1.0);
  //glUniform4fv(faceColourLoc,1,faceColour);
  
  // glDrawArrays(GL_TRIANGLES, 0, 18);
  // we can draw sides separately with different colors
  
  // base square
  glUniform4fv(faceColourLoc, 1, vec4(1.0, 0.0, 0.0, 1.0)); // red
  glDrawArrays(GL_TRIANGLES, 0, 6);
  
  // side 1
  glUniform4fv(faceColourLoc, 1, vec4(0.0, 1.0, 0.0, 1.0)); // Green
  glDrawArrays(GL_TRIANGLES, 6, 3);
  
  // side 2
  glUniform4fv(faceColourLoc, 1, vec4(0.0, 0.0, 1.0, 1.0)); // Blue
  glDrawArrays(GL_TRIANGLES, 9, 3);
  
  // side 3
  glUniform4fv(faceColourLoc, 1, vec4(1.0, 1.0, 0.0, 1.0)); 
  glDrawArrays(GL_TRIANGLES, 12, 3);
  
  // side 4
  glUniform4fv(faceColourLoc, 1, vec4(0.0, 1.0, 1.0, 1.0));
  glDrawArrays(GL_TRIANGLES, 15, 3);
  
  glutSwapBuffers();
}

void idle()
{
  
}

//----------------------------------------------------------------------------

void keyboard( unsigned char key, int x, int y )
{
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
    theta_x += 0.5;
    break;
  case 'y':
    theta_y += 0.5;
    break;
  case 'z':
    theta_z += 0.5;
    break;
  // NEW: toggle projection with 'p'
  case 'p':
    isOrtho = !isOrtho;
    break;
  }
  glutPostRedisplay();
}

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

//----------------------------------------------------------------------------

int main( int argc, char **argv )
{
    glutInit( &argc, argv );
    glutInitDisplayMode( GLUT_RGBA | GLUT_DOUBLE );
    glutInitWindowSize( 512, 512 );

    // If you are using freeglut, the next two lines will check if 
    // the code is truly 3.2. Otherwise, comment them out
    
    glutInitContextVersion( 3, 2 );
    glutInitContextProfile( GLUT_CORE_PROFILE );

    glutCreateWindow( "Pyramid with Model View Projection" );

    glewInit();

    init();

    glutDisplayFunc( display );
    glutKeyboardFunc( keyboard );
    glutSpecialFunc(arrow);

    glutMainLoop();
    return 0;
}
