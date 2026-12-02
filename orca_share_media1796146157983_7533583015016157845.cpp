/*
 * Project: Highway Racer - 2D Car Racing Game
 * Language: C++
 * Graphics: OpenGL + FreeGLUT
 *
 * Controls:
 *   LEFT / A  : Move car left
 *   RIGHT / D : Move car right
 *   SPACE     : Start / Restart after Game Over
 *   ESC       : Exit
 *
 * Build (MinGW example):
 *   g++ highway_racer.cpp -o highway_racer.exe -lfreeglut -lopengl32 -lglu32
 */

#include <GL/freeglut.h>
#include <cstdlib>
#include <ctime>
#include <string>
#include <sstream>
#include <algorithm>

const int WINDOW_WIDTH = 600;
const int WINDOW_HEIGHT = 800;

const float ROAD_LEFT = 120.0f;
const float ROAD_RIGHT = 480.0f;
const float ROAD_WIDTH = ROAD_RIGHT - ROAD_LEFT;

float playerX = 280.0f;
const float playerY = 105.0f;
const float CAR_WIDTH = 48.0f;
const float CAR_HEIGHT = 82.0f;
const float PLAYER_SPEED = 24.0f;

float enemyX[3] = {165.0f, 285.0f, 405.0f};
float enemyY[3] = {850.0f, 1120.0f, 1390.0f};
float enemySpeed = 5.0f;

float laneLineOffset = 0.0f;
int score = 0;
bool gameOver = false;
bool gameStarted = false;

void drawText(float x, float y, const std::string& text,
              void* font = GLUT_BITMAP_HELVETICA_18) {
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(font, c);
    }
}

void drawRect(float x, float y, float width, float height,
              float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + width, y);
        glVertex2f(x + width, y + height);
        glVertex2f(x, y + height);
    glEnd();
}

void drawCar(float x, float y, float r, float g, float b) {
    // Main body
    drawRect(x, y, CAR_WIDTH, CAR_HEIGHT, r, g, b);

    // Windows
    drawRect(x + 8, y + 48, CAR_WIDTH - 16, 23, 0.65f, 0.85f, 1.0f);
    drawRect(x + 8, y + 10, CAR_WIDTH - 16, 18, 0.15f, 0.20f, 0.25f);

    // Wheels
    drawRect(x - 5, y + 12, 6, 19, 0.05f, 0.05f, 0.05f);
    drawRect(x + CAR_WIDTH - 1, y + 12, 6, 19, 0.05f, 0.05f, 0.05f);
    drawRect(x - 5, y + 55, 6, 19, 0.05f, 0.05f, 0.05f);
    drawRect(x + CAR_WIDTH - 1, y + 55, 6, 19, 0.05f, 0.05f, 0.05f);

    // Headlights
    drawRect(x + 5, y + CAR_HEIGHT - 5, 10, 5, 1.0f, 1.0f, 0.55f);
    drawRect(x + CAR_WIDTH - 15, y + CAR_HEIGHT - 5, 10, 5, 1.0f, 1.0f, 0.55f);
}

void drawRoad() {
    // Grass/background
    drawRect(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, 0.12f, 0.48f, 0.16f);

    // Road
    drawRect(ROAD_LEFT, 0, ROAD_WIDTH, WINDOW_HEIGHT, 0.20f, 0.20f, 0.22f);

    // Road edges
    drawRect(ROAD_LEFT, 0, 8, WINDOW_HEIGHT, 1.0f, 1.0f, 1.0f);
    drawRect(ROAD_RIGHT - 8, 0, 8, WINDOW_HEIGHT, 1.0f, 1.0f, 1.0f);

    // Dashed lane dividers
    glColor3f(1.0f, 1.0f, 1.0f);
    for (int lane = 1; lane <= 2; ++lane) {
        float x = ROAD_LEFT + lane * (ROAD_WIDTH / 3.0f) - 3.0f;
        for (float y = -100.0f + laneLineOffset; y < WINDOW_HEIGHT; y += 120.0f) {
            drawRect(x, y, 6, 65, 1.0f, 1.0f, 1.0f);
        }
    }
}

void drawHUD() {
    drawRect(0, WINDOW_HEIGHT - 55, WINDOW_WIDTH, 55, 0.05f, 0.05f, 0.08f);
    std::ostringstream scoreText;
    scoreText << "Score: " << score;
    drawText(20, WINDOW_HEIGHT - 35, scoreText.str());
    drawText(390, WINDOW_HEIGHT - 35, "HIGHWAY RACER");
}

bool isCollision(float x1, float y1, float x2, float y2) {
    const float margin = 9.0f;
    return (x1 + margin < x2 + CAR_WIDTH - margin &&
            x1 + CAR_WIDTH - margin > x2 + margin &&
            y1 + margin < y2 + CAR_HEIGHT - margin &&
            y1 + CAR_HEIGHT - margin > y2 + margin);
}

void resetGame() {
    playerX = 280.0f;
    enemyX[0] = 165.0f;
    enemyX[1] = 285.0f;
    enemyX[2] = 405.0f;
    enemyY[0] = 850.0f;
    enemyY[1] = 1120.0f;
    enemyY[2] = 1390.0f;
    enemySpeed = 5.0f;
    laneLineOffset = 0.0f;
    score = 0;
    gameOver = false;
    gameStarted = true;
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    drawRoad();
    drawCar(playerX, playerY, 0.10f, 0.35f, 0.95f);

    for (int i = 0; i < 3; ++i) {
        drawCar(enemyX[i], enemyY[i], 0.90f, 0.15f, 0.12f);
    }

    drawHUD();

    if (!gameStarted && !gameOver) {
        drawRect(65, 300, 470, 170, 0.02f, 0.02f, 0.04f);
        drawText(175, 420, "HIGHWAY RACER", GLUT_BITMAP_TIMES_ROMAN_24);
        drawText(130, 375, "Press SPACE to start");
        drawText(105, 340, "Use LEFT/RIGHT arrows or A/D to move");
    }

    if (gameOver) {
        drawRect(65, 300, 470, 190, 0.02f, 0.02f, 0.04f);
        drawText(220, 440, "GAME OVER", GLUT_BITMAP_TIMES_ROMAN_24);

        std::ostringstream finalScore;
        finalScore << "Your score: " << score;
        drawText(225, 395, finalScore.str());

        drawText(145, 350, "Press SPACE to play again");
        drawText(190, 320, "Press ESC to exit");
    }

    glutSwapBuffers();
}

void update(int) {
    if (gameStarted && !gameOver) {
        laneLineOffset += enemySpeed;
        if (laneLineOffset >= 120.0f) {
            laneLineOffset = 0.0f;
        }

        for (int i = 0; i < 3; ++i) {
            enemyY[i] -= enemySpeed;

            if (isCollision(playerX, playerY, enemyX[i], enemyY[i])) {
                gameOver = true;
            }

            if (enemyY[i] + CAR_HEIGHT < 0.0f) {
                enemyY[i] = WINDOW_HEIGHT + 80.0f + (std::rand() % 250);
                int lane = std::rand() % 3;
                enemyX[i] = ROAD_LEFT + 60.0f + lane * 120.0f;
                score += 10;

                if (score > 0 && score % 50 == 0) {
                    enemySpeed = std::min(enemySpeed + 0.4f, 11.0f);
                }
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0); // approximately 60 updates per second
}

void specialKeys(int key, int, int) {
    if (!gameStarted || gameOver) return;

    if (key == GLUT_KEY_LEFT) {
        playerX -= PLAYER_SPEED;
    } else if (key == GLUT_KEY_RIGHT) {
        playerX += PLAYER_SPEED;
    }

    playerX = std::max(ROAD_LEFT + 15.0f,
                       std::min(playerX, ROAD_RIGHT - CAR_WIDTH - 15.0f));
    glutPostRedisplay();
}

void keyboard(unsigned char key, int, int) {
    if (key == 27) { // ESC
        std::exit(0);
    }

    if (key == ' ' && (!gameStarted || gameOver)) {
        resetGame();
    }

    if (gameStarted && !gameOver) {
        if (key == 'a' || key == 'A') {
            playerX -= PLAYER_SPEED;
        } else if (key == 'd' || key == 'D') {
            playerX += PLAYER_SPEED;
        }

        playerX = std::max(ROAD_LEFT + 15.0f,
                           std::min(playerX, ROAD_RIGHT - CAR_WIDTH - 15.0f));
    }

    glutPostRedisplay();
}

void initialize() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, WINDOW_WIDTH, 0.0, WINDOW_HEIGHT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(100, 50);
    glutCreateWindow("Highway Racer - OpenGL GLUT Game");

    initialize();

    glutDisplayFunc(display);
    glutSpecialFunc(specialKeys);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, update, 0);

    glutMainLoop();
    return 0;
}
