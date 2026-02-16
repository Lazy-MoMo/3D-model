#include <GL/glut.h>
#include <iostream>
#include <cmath>
#include <cstring>

// Global variables
float translateX = 0.0f, translateY = 0.0f, translateZ = 0.0f;
float rotateX = 0.0f, rotateY = 0.0f;
float scaleX = 1.0f, scaleY = 1.0f, scaleZ = 1.0f;
float shearXY = 0.0f, shearXZ = 0.0f;

int currentMode = 1; // 1: Translation, 2: Rotation, 3: Scaling, 4: Shearing
const float TRANSFORMATION_STEP = 5.0f;
const float SCALE_STEP = 0.1f;
const float SHEAR_STEP = 0.1f;
const float MIN_SCALE = 0.1f;

// Function prototypes
void display();
void reshape(int w, int h);
void keyboard(unsigned char key, int x, int y);
void specialKeys(int key, int x, int y);
void init();
void drawAxes();
void drawCube();
void applyShearMatrix();
void resetTransformations();
void printInstructions();

// Initialization
void init() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    
    GLfloat ambientLight[] = { 0.5f, 0.5f, 0.5f, 1.0f };
    GLfloat diffuseLight[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat lightPosition[] = { 5.0f, 5.0f, 5.0f, 0.0f };
    
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambientLight);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuseLight);
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(5.0f, 5.0f, 5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
}

// Draw coordinate axes
void drawAxes() {
    glDisable(GL_LIGHTING);
    glLineWidth(2.0f);
    
    glBegin(GL_LINES);
    // X-axis (Red)
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(3.0f, 0.0f, 0.0f);
    
    // Y-axis (Green)
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 3.0f, 0.0f);
    
    // Z-axis (Blue)
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 3.0f);
    glEnd();
    
    glEnable(GL_LIGHTING);
    glLineWidth(1.0f);
}

// Draw a cube
void drawCube() {
    glEnable(GL_LIGHTING);
    glColor3f(0.8f, 0.8f, 0.8f);
    glutSolidCube(1.0f);
}

// Apply custom shear matrix
void applyShearMatrix() {
    GLfloat shearMatrix[16] = {
        1.0f, shearXY, shearXZ, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };
    glMultMatrixf(shearMatrix);
}

// Display callback
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(5.0f, 5.0f, 5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    
    // Draw axes
    drawAxes();
    
    // Apply transformations
    glPushMatrix();
    
    // 1. Translation
    glTranslatef(translateX, translateY, translateZ);
    
    // 2. Rotation
    glRotatef(rotateX, 1.0f, 0.0f, 0.0f);
    glRotatef(rotateY, 0.0f, 1.0f, 0.0f);
    
    // 3. Scaling
    glScalef(scaleX, scaleY, scaleZ);
    
    // 4. Shearing
    applyShearMatrix();
    
    // Draw cube
    drawCube();
    
    glPopMatrix();
    
    // Display 2D text information
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 800, 600, 0);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glColor3f(1.0f, 1.0f, 1.0f);
    
    // Display current mode
    void *font = GLUT_BITMAP_HELVETICA_18;
    char modeText[50];
    
    switch(currentMode) {
        case 1:
            sprintf(modeText, "Mode: TRANSLATION");
            break;
        case 2:
            sprintf(modeText, "Mode: ROTATION");
            break;
        case 3:
            sprintf(modeText, "Mode: SCALING");
            break;
        case 4:
            sprintf(modeText, "Mode: SHEARING");
            break;
    }
    
    glRasterPos2f(10, 20);
    for(char *c = modeText; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
    
    // Display transformation values
    char valueText[100];
    int yPos = 50;
    
    sprintf(valueText, "Translation: X=%.2f Y=%.2f Z=%.2f", translateX, translateY, translateZ);
    glRasterPos2f(10, yPos);
    for(char *c = valueText; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
    
    yPos += 25;
    sprintf(valueText, "Rotation: X=%.2f Y=%.2f", rotateX, rotateY);
    glRasterPos2f(10, yPos);
    for(char *c = valueText; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
    
    yPos += 25;
    sprintf(valueText, "Scale: X=%.2f Y=%.2f Z=%.2f", scaleX, scaleY, scaleZ);
    glRasterPos2f(10, yPos);
    for(char *c = valueText; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
    
    yPos += 25;
    sprintf(valueText, "Shear: XY=%.2f XZ=%.2f", shearXY, shearXZ);
    glRasterPos2f(10, yPos);
    for(char *c = valueText; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
    
    // Display instructions
    yPos += 50;
    glRasterPos2f(10, yPos);
    char instrText[] = "Press 1-4 to change mode, Arrow Keys to transform, R to reset, Q/ESC to exit";
    for(char *c = instrText; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
    }
    
    glEnable(GL_LIGHTING);
    glEnable(GL_DEPTH_TEST);
    
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    
    glutSwapBuffers();
}

// Reshape callback
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    
    float aspect = (float)w / (float)h;
    if (w <= h) {
        glOrtho(-3.0, 3.0, -3.0/aspect, 3.0/aspect, 0.1, 100.0);
    } else {
        glOrtho(-3.0*aspect, 3.0*aspect, -3.0, 3.0, 0.1, 100.0);
    }
    
    glMatrixMode(GL_MODELVIEW);
}

// Reset transformations
void resetTransformations() {
    translateX = translateY = translateZ = 0.0f;
    rotateX = rotateY = 0.0f;
    scaleX = scaleY = scaleZ = 1.0f;
    shearXY = shearXZ = 0.0f;
    std::cout << "All transformations reset to default values." << std::endl;
}

// Keyboard callback
void keyboard(unsigned char key, int x, int y) {
    switch(key) {
        case '1':
            currentMode = 1;
            std::cout << "Switched to Translation mode" << std::endl;
            break;
        case '2':
            currentMode = 2;
            std::cout << "Switched to Rotation mode" << std::endl;
            break;
        case '3':
            currentMode = 3;
            std::cout << "Switched to Scaling mode" << std::endl;
            break;
        case '4':
            currentMode = 4;
            std::cout << "Switched to Shearing mode" << std::endl;
            break;
        case 'r':
        case 'R':
            resetTransformations();
            break;
        case 'q':
        case 'Q':
        case 27: // ESC
            exit(0);
            break;
    }
    
    glutPostRedisplay();
}

// Special keys callback for arrow keys
void specialKeys(int key, int x, int y) {
    switch(currentMode) {
        case 1: // Translation
            if (key == GLUT_KEY_LEFT) {
                translateX -= TRANSFORMATION_STEP * 0.1f;
            } else if (key == GLUT_KEY_RIGHT) {
                translateX += TRANSFORMATION_STEP * 0.1f;
            } else if (key == GLUT_KEY_UP) {
                translateY += TRANSFORMATION_STEP * 0.1f;
            } else if (key == GLUT_KEY_DOWN) {
                translateY -= TRANSFORMATION_STEP * 0.1f;
            }
            break;
            
        case 2: // Rotation
            if (key == GLUT_KEY_LEFT) {
                rotateY -= TRANSFORMATION_STEP;
            } else if (key == GLUT_KEY_RIGHT) {
                rotateY += TRANSFORMATION_STEP;
            } else if (key == GLUT_KEY_UP) {
                rotateX += TRANSFORMATION_STEP;
            } else if (key == GLUT_KEY_DOWN) {
                rotateX -= TRANSFORMATION_STEP;
            }
            break;
            
        case 3: // Scaling
            if (key == GLUT_KEY_LEFT) {
                scaleX -= SCALE_STEP;
                if (scaleX < MIN_SCALE) scaleX = MIN_SCALE;
            } else if (key == GLUT_KEY_RIGHT) {
                scaleX += SCALE_STEP;
            } else if (key == GLUT_KEY_UP) {
                scaleY += SCALE_STEP;
            } else if (key == GLUT_KEY_DOWN) {
                scaleY -= SCALE_STEP;
                if (scaleY < MIN_SCALE) scaleY = MIN_SCALE;
            }
            break;
            
        case 4: // Shearing
            if (key == GLUT_KEY_LEFT) {
                shearXY -= SHEAR_STEP;
            } else if (key == GLUT_KEY_RIGHT) {
                shearXY += SHEAR_STEP;
            } else if (key == GLUT_KEY_UP) {
                shearXZ += SHEAR_STEP;
            } else if (key == GLUT_KEY_DOWN) {
                shearXZ -= SHEAR_STEP;
            }
            break;
    }
    
    glutPostRedisplay();
}

// Main function
int main(int argc, char *argv[]) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("3D Computer Graphics Transformations - Lab 5");
    
    init();
    
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    
    std::cout << "=== Computer Graphics Lab 5: 3D Transformations ===" << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  1-4: Switch transformation mode" << std::endl;
    std::cout << "  Arrow Keys: Apply transformation" << std::endl;
    std::cout << "  R: Reset all transformations" << std::endl;
    std::cout << "  Q/ESC: Exit" << std::endl;
    std::cout << std::endl;
    
    glutMainLoop();
    return 0;
}
