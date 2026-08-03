/*     Offline  Game

Student: 1
Name: MD Tanbir Hasan Naeem
ID: 41230301583

Student 2
Name: Asif
ID: 41230201221

*/
#include <GL/glut.h>
#include <cmath>  
#include <ctime>
#include <cstdio>
#include <cstdlib>

//========================
// Window
//========================
const int WORLD_WIDTH = 500;
const int WORLD_HEIGHT = 500;

int windowWidth = WORLD_WIDTH;
int windowHeight = WORLD_HEIGHT;

//========================
// Players
//========================
float square1X = 150, square1Y = 250;
float square2X = 350, square2Y = 250;

float triangleX = 250, triangleY = 100;
float targetX = 250, targetY = 100;

const float squareSize = 40;
const float triangleSize = 20;

//========================
// Game
//========================
bool levelComplete = false;
int level = 1;
int score = 0;
float triangleSpeed = 0.1f;
float gapSize = 80;   // gap space between squares

//========================
float limit(float value)
{
    if(value < 25) return 25;
    if(value > 475) return 475;
    return value;
}

//========================
void drawText(float x,float y,const char *text)
{
    glRasterPos2f(x,y);
    while(*text)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,*text);
        text++;
    }
}

//========================
void drawSquare(float x, float y)
{
    glColor3f(0.1f,0.8f,0.2f);
    glBegin(GL_QUADS);
    glVertex2f(x-squareSize,y-squareSize);
    glVertex2f(x+squareSize,y-squareSize);
    glVertex2f(x+squareSize,y+squareSize);
    glVertex2f(x-squareSize,y+squareSize);
    glEnd();
}

//========================
void drawGap()
{
    glColor3f(1,1,1);
    drawText(200, 300, "Gap Here!");
}

//========================
void drawTriangle()
{
    glColor3f(1,0.2,0.2);
    glBegin(GL_TRIANGLES);
    glVertex2f(triangleX,triangleY+triangleSize);
    glVertex2f(triangleX-triangleSize,triangleY-triangleSize);
    glVertex2f(triangleX+triangleSize,triangleY-triangleSize);
    glEnd();
}

//========================
// Check if triangle is inside gap
void checkLevelComplete()
{
    float midX = (square1X + square2X) / 2.0f;
    float midY = (square1Y + square2Y) / 2.0f;

    // gap defined around mid point
    if(fabs(triangleX - midX) < gapSize/2 &&
       fabs(triangleY - midY) < gapSize/2)
    {
        levelComplete = true;
        score += 100;
    }
}

//========================
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    drawSquare(square1X, square1Y);
    drawSquare(square2X, square2Y);
    drawTriangle();
    drawGap();

    char text[60];
    snprintf(text,sizeof(text),"Level : %d",level);
    glColor3f(1,1,1);
    drawText(10,480,text);

    snprintf(text,sizeof(text),"Score : %d",score);
    drawText(10,460,text);

    if(levelComplete) {
        glColor3f(1,1,0);
        drawText(150,250,"LEVEL COMPLETE!");
        drawText(120,220,"Press N for Next Level");
    }

    glutSwapBuffers();
}

//========================
void update(int value)
{
    if(!levelComplete)
    {
        triangleX += (targetX - triangleX) * triangleSpeed;
        triangleY += (targetY - triangleY) * triangleSpeed;

        triangleX = limit(triangleX);
        triangleY = limit(triangleY);

        checkLevelComplete();
    }

    glutPostRedisplay();
    glutTimerFunc(16,update,0);
}

//========================
void nextLevel()
{
    level++;
    levelComplete = false;
    triangleX = 250; triangleY = 100;
    targetX = 250; targetY = 100;

    // difficulty increase
    triangleSpeed += 0.02f;
    gapSize -= 10;   // gap ছোট হবে

    if(gapSize < 30) gapSize = 30; // minimum gap

    // random background color
    float r = (rand()%100)/100.0f;
    float g = (rand()%100)/100.0f;
    float b = (rand()%100)/100.0f;
    glClearColor(r,g,b,1);
}

//========================
void keyboard(unsigned char key,int x,int y)
{
    if(key=='n'||key=='N')
    {
        if(levelComplete) nextLevel();
        return;
    }

    float speed=20;
    switch(key)
    {
        // Square1 control (WASD)
        case 'w': case 'W': square1Y+=speed; break;
        case 's': case 'S': square1Y-=speed; break;
        case 'a': case 'A': square1X-=speed; break;
        case 'd': case 'D': square1X+=speed; break;
    }

    square1X=limit(square1X);
    square1Y=limit(square1Y);
    glutPostRedisplay();
}

//========================
// Special keys for Arrow control
void specialKeys(int key,int x,int y)
{
    float speed=20;
    switch(key)
    {
        case GLUT_KEY_UP: square2Y+=speed; break;
        case GLUT_KEY_DOWN: square2Y-=speed; break;
        case GLUT_KEY_LEFT: square2X-=speed; break;
        case GLUT_KEY_RIGHT: square2X+=speed; break;
    }
    square2X=limit(square2X);
    square2Y=limit(square2Y);
    glutPostRedisplay();
}

//========================
void mouse(int button,int state,int x,int y)
{
    if(button==GLUT_LEFT_BUTTON && state==GLUT_UP && !levelComplete)
    {
        targetX=limit((float)x*WORLD_WIDTH/windowWidth);
        targetY=limit((float)(windowHeight-y)*WORLD_HEIGHT/windowHeight);
    }
}

//========================
void reshape(int w,int h)
{
    windowWidth=w; windowHeight=h;
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,WORLD_WIDTH,0,WORLD_HEIGHT);
    glMatrixMode(GL_MODELVIEW);
}

//========================
void init()
{
    glClearColor(0,0,0,1);
}

//========================
int main(int argc,char **argv)
{
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB);
    glutInitWindowSize(WORLD_WIDTH,WORLD_HEIGHT);
    glutCreateWindow("Gap Space Triangle Game");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouse);
    glutReshapeFunc(reshape);
    glutTimerFunc(16,update,0);

    glutMainLoop();
    return 0;
}
