#include <GL/glut.h>
#include <cmath>

float walkAngle = 0.0f;
const float walkSpeed = 0.4f; // Speed of walking animation (adjust for slower/faster)

float camX = 0.0f, camY = 3.0f, camZ = 10.0f;
float rotX = 0.0f, rotY = 0.0f;
int lastMouseX, lastMouseY;
bool mouseDown = false;

// Draw limb (cuboid with claws) pivoting at the top (shoulder/hip)
void drawClawedLimb(float width, float height) {
    // Limb pivot at top, so cube is translated down by half height
    glPushMatrix();
    glTranslatef(0.0f, -height / 2.0f, 0.0f);
    glScalef(width, height, width);
    glutSolidCube(1.0);
    glPopMatrix();

    // Claws at bottom edge
    for (float dx = -0.08f; dx <= 0.08f; dx += 0.08f) {
        glPushMatrix();
        glTranslatef(dx, -height, 0.1f);
        glRotatef(-30, 1, 0, 0);
        glutSolidCone(0.03f, 0.1f, 8, 2);
        glPopMatrix();
    }
}

void drawArm(float x, float y, float z, float angle) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(angle, 1, 0, 0);  // Swing forward/back along X axis
    drawClawedLimb(0.2f, 0.5f);
    glPopMatrix();
}

void drawLeg(float x, float y, float z, float angle) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(angle, 1, 0, 0);  // Swing forward/back along X axis
    drawClawedLimb(0.25f, 0.8f);
    glPopMatrix();
}

void drawTail() {
    glPushMatrix();
    glTranslatef(0.0f, -0.4f, -0.35f);
    glRotatef(-40.0f, 1, 0, 0);
    glScalef(0.1f, 0.1f, 0.6f);
    glutSolidCube(1.0);
    glPopMatrix();
}

void drawHead() {
    glPushMatrix();
    glTranslatef(0.0f, 0.75f, 0.0f);

    // Neck
    glPushMatrix();
    glScalef(0.3f, 0.25f, 0.3f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Head above neck
    glTranslatef(0.0f, 0.4f, 0.0f);

    // Head shape
    glPushMatrix();
    glScalef(0.5f, 0.5f, 0.7f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Eyes (glowing red)
    glColor3f(1.0f, 0.0f, 0.0f);
    glPushMatrix();
    glTranslatef(-0.15f, 0.1f, 0.35f);
    glutSolidSphere(0.05, 12, 12);
    glTranslatef(0.3f, 0.0f, 0.0f);
    glutSolidSphere(0.05, 12, 12);
    glPopMatrix();

    // Snout (dark gray)
    glColor3f(0.2f, 0.2f, 0.2f);
    glPushMatrix();
    glTranslatef(0.0f, -0.1f, 0.5f);
    glScalef(0.2f, 0.2f, 0.5f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Ears (dark gray)
    glPushMatrix();
    glTranslatef(-0.25f, 0.25f, 0.0f);
    glutSolidCone(0.1f, 0.25f, 12, 2);
    glTranslatef(0.5f, 0.0f, 0.0f);
    glutSolidCone(0.1f, 0.25f, 12, 2);
    glPopMatrix();

    glPopMatrix();
}

void drawTorso() {
    glPushMatrix();
    glScalef(0.6f, 1.2f, 0.5f);
    glutSolidCube(1.0);
    glPopMatrix();
}

void drawWolf() {
    glPushMatrix();
    glColor3f(0.3f, 0.3f, 0.3f); // wolf gray

    drawTorso();

    // Calculate limb angles for "marching" style:
    // Legs swing opposite each other, arms swing opposite legs
    float legAngle = 45.0f * sin(walkAngle);
    float armAngle = 45.0f * sin(walkAngle);

    // Legs attached below torso, adjust Y so legs connect properly
    drawLeg(-0.18f, -0.6f, 0.1f, legAngle);   // Left leg
    drawLeg(0.18f, -0.6f, 0.1f, -legAngle);  // Right leg

    // Arms attached upper torso sides
    drawArm(-0.4f, 0.4f, 0.1f, -armAngle);  // left arm (opposite to left leg)
    drawArm(0.4f, 0.4f, 0.1f, armAngle);    // right arm

    // Tail behind and below torso
    drawTail();

    // Head sitting properly on torso (no extra translation)
    drawHead();

    glPopMatrix();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(camX, camY, camZ, 0.0, 0.5, 0.0, 0.0, 1.0, 0.0);

    drawWolf();

    glutSwapBuffers();
}

// Timer callback for controlled animation speed (~30 FPS)
void timer(int value) {
    walkAngle += walkSpeed;
    if (walkAngle > 2 * 3.1415f) walkAngle -= 2 * 3.1415f;

    glutPostRedisplay();
    glutTimerFunc(33, timer, 0); // 33ms ~ 30 FPS
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / (double)h, 1.0, 200.0);
    glMatrixMode(GL_MODELVIEW);
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        mouseDown = (state == GLUT_DOWN);
        lastMouseX = x;
        lastMouseY = y;
    }
}

void motion(int x, int y) {
    if (mouseDown) {
        rotY += (x - lastMouseX) * 0.2f;
        rotX += (y - lastMouseY) * 0.2f;

        lastMouseX = x;
        lastMouseY = y;

        camX = 10.0f * sin(rotY * 0.0174533f);
        camZ = 10.0f * cos(rotY * 0.0174533f);
        camY = 3.0f + rotX * 0.05f;

        if (camY < 1.0f) camY = 1.0f;
        if (camY > 10.0f) camY = 10.0f;
    }
    glutPostRedisplay();
}

void init() {
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.0f, 0.0f, 0.1f, 1.0f);
    glEnable(GL_COLOR_MATERIAL);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(900, 700);
    glutCreateWindow("Scary Bipedal Wolf - Minecraft Style Walking");

    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);

    // Use timer instead of idle for smooth animation speed control
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}
