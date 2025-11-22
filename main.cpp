// NOTE: Sphere generation algorithm based on standard UV sphere tessellation
// ?? ????? ????? ????????? ??? ???????? ????? ?????? ????? (UV Sphere)
#include <SFML/Window/ContextSettings.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "shader_program.h"
#include "model.h"
#include "Object3D.h"
#include <vector>
#include <memory>
#include <SFML/Window/ContextSettings.hpp>
#include <glm/ext/matrix_clip_space.hpp> 
#include <SFML/Window/VideoMode.hpp>

#define WINDOW_HEIGHT 800
#define WINDOW_WIDTH 800

using namespace std;
using namespace sf;
using namespace glm;

// -----------------------------------------------------
//   FUNCTION TO GENERATE SPHERE (POSITIONS + COLORS)
// -----------------------------------------------------

void generateSphere(vector<vec3>& positions, vector<vec3>& colors, int stacks, int slices)
{
    for (int i = 0; i < stacks; i++) {
        float phi1 = glm::pi<float>() * float(i) / stacks;
        float phi2 = glm::pi<float>() * float(i + 1) / stacks;

        for (int j = 0; j < slices; j++) {
            float theta1 = 2 * glm::pi<float>() * float(j) / slices;
            float theta2 = 2 * glm::pi<float>() * float(j + 1) / slices;

            // 4 ???? ?????? ??????
            vec3 p1 = {
                sin(phi1) * cos(theta1),
                cos(phi1),
                sin(phi1) * sin(theta1)
            };

            vec3 p2 = {
                sin(phi2) * cos(theta1),
                cos(phi2),
                sin(phi2) * sin(theta1)
            };

            vec3 p3 = {
                sin(phi2) * cos(theta2),
                cos(phi2),
                sin(phi2) * sin(theta2)
            };

            vec3 p4 = {
                sin(phi1) * cos(theta2),
                cos(phi1),
                sin(phi1) * sin(theta2)
            };

            // -------- First Triangle --------
            positions.push_back(p1);
            positions.push_back(p2);
            positions.push_back(p3);

            // ??? ?????? ??? ???
            vec3 c1 = vec3(float(rand()) / RAND_MAX, float(rand()) / RAND_MAX, float(rand()) / RAND_MAX);
            colors.push_back(c1);
            colors.push_back(c1);
            colors.push_back(c1);

            // -------- Second Triangle --------
            positions.push_back(p1);
            positions.push_back(p3);
            positions.push_back(p4);

            vec3 c2 = vec3(float(rand()) / RAND_MAX, float(rand()) / RAND_MAX, float(rand()) / RAND_MAX);
            colors.push_back(c2);
            colors.push_back(c2);
            colors.push_back(c2);
        }
    }
}

int main() {
    ContextSettings ctxSettings;
    ctxSettings.minorVersion = 3;
    ctxSettings.majorVersion = 3;
    ctxSettings.depthBits = 24;

    Window window(VideoMode({ WINDOW_WIDTH,WINDOW_HEIGHT }), "3 Shapes Project", Style::Default, State::Windowed, ctxSettings);
    window.setActive(true);

    if (glewInit() != GLEW_OK) return -1;

    glEnable(GL_DEPTH_TEST);

    // ----------------------------------------------------------
    //     EXISTING TETRAHEDRON + CUBE AS THEY ARE
    // ----------------------------------------------------------

    vector<vec3> tetrahedronPositions = {};
    // same code as before…
    tetrahedronPositions = {
        { 1, 1, 1 },{ 1,-1,-1 },{ -1,1,-1 },
        { 1, 1, 1 },{ 1,-1,-1 },{ -1,-1,1 },
        { 1,-1,-1 },{ -1,1,-1 },{ -1,-1,1 },
        { 1, 1, 1 },{ -1,1,-1 },{ -1,-1,1 }
    };

    vector<vec3> tetrahedronColors;
    for (int face = 0; face < 4; face++) {
        vec3 col;
        if (face == 0) col = { 1,1,1 };
        if (face == 1) col = { 1,0,0 };
        if (face == 2) col = { 0,1,0 };
        if (face == 3) col = { 0,0,1 };
        for (int i = 0; i < 3; i++) tetrahedronColors.push_back(col);
    }
    // Cube
    vector<vec3> cubePositions = {
        {-1,-1,1},{1,-1,1},{1,1,1},
        {-1,-1,1},{1,1,1},{-1,1,1},
        {-1,-1,-1},{-1,1,-1},{1,1,-1},
        {-1,-1,-1},{1,1,-1},{1,-1,-1},
        {-1,-1,-1},{-1,-1,1},{-1,1,1},
        {-1,-1,-1},{-1,1,1},{-1,1,-1},
        {1,-1,-1},{1,1,-1},{1,1,1},
        {1,-1,-1},{1,1,1},{1,-1,1},
        {-1,1,-1},{-1,1,1},{1,1,1},
        {-1,1,-1},{1,1,1},{1,1,-1},
        {-1,-1,-1},{1,-1,-1},{1,-1,1},
        {-1,-1,-1},{1,-1,1},{-1,-1,1}
    };

    vector<vec3> cubeColors;
    for (int face = 0; face < 6; face++) {
        vec3 col;
        if (face == 0) col = { 1,0,0 };
        if (face == 1) col = { 0,1,0 };
        if (face == 2) col = { 0,0,1 };
        if (face == 3) col = { 1,1,0 };
        if (face == 4) col = { 1,0,1 };
        if (face == 5) col = { 0,1,1 };
        for (int i = 0; i < 6; i++) cubeColors.push_back(col);
    }

    // ----------------------------------------------------------
    //     GENERATE THE SPHERE
    // ----------------------------------------------------------
    vector<vec3> spherePositions;
    vector<vec3> sphereColors;

    generateSphere(spherePositions, sphereColors, 20, 20);

    Model tetrahedron(tetrahedronPositions, tetrahedronColors);
    Model cube(cubePositions, cubeColors);
    Model sphere(spherePositions, sphereColors);

    ShaderProgram shaderProgram("shaders/shader.vert", "shaders/shader.frag");
    if (shaderProgram.getError()) return -1;

    GLuint modelMatrixLocation = glGetUniformLocation(shaderProgram.getProgram(), "model");
    GLuint viewMatrixLocation = glGetUniformLocation(shaderProgram.getProgram(), "view");
    GLuint perspectiveMatrixLocation = glGetUniformLocation(shaderProgram.getProgram(), "perspective");

    glUseProgram(shaderProgram.getProgram());

    vec3 cameraPos(0, 0, 3);
    vec3 cameraFront(0, 0, -1);
    vec3 cameraUp(0, 1, 0);

    mat4 perspectiveMatrix = perspective(55.f, (float)WINDOW_WIDTH / WINDOW_HEIGHT, 0.01f, 100.0f);
    glUniformMatrix4fv(perspectiveMatrixLocation, 1, GL_FALSE, &perspectiveMatrix[0][0]);

    float angle = 0.f;
    Clock clock;
    float cameraSpeed = 4.0f;    // ???? ??????
    Clock deltaClock;

    bool running = true;
    while (running) {
        while (const optional event = window.pollEvent()) {
            if (event->is<Event::Closed>()) running = false;
        }
        float dt = deltaClock.restart().asSeconds();
        angle += dt;

        // ???? ???????? WASD

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
            cameraPos += cameraFront * cameraSpeed * dt;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
            cameraPos -= cameraFront * cameraSpeed * dt;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
            cameraPos += normalize(cross(cameraFront, cameraUp)) * cameraSpeed * dt;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
            cameraPos -= normalize(cross(cameraFront, cameraUp)) * cameraSpeed * dt;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
            cameraPos += cameraUp * cameraSpeed * dt;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift))
            cameraPos -= cameraUp * cameraSpeed * dt;



        mat4 viewMatrix = lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        glUniformMatrix4fv(viewMatrixLocation, 1, GL_FALSE, &viewMatrix[0][0]);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // ------------------- Tetrahedron (rotate X) -------------------
        mat4 tetraMat = translate(mat4(1.f), vec3(-3, 0, -8));
        // tetraMat = rotate(tetraMat, angle, vec3(1, 0, 0));
        glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &tetraMat[0][0]);
        tetrahedron.draw();

        // ------------------- Cube (rotate Y) -------------------
        mat4 cubeMat = translate(mat4(1.f), vec3(0, 0, -8));
        // cubeMat = rotate(cubeMat, angle * 0.7f, vec3(0, 1, 0));
        glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &cubeMat[0][0]);
        cube.draw();
        // ------------------- Sphere (up/down motion) -------------------
       // float height = sin(angle) * 0.7f;
        mat4 sphereMat = translate(mat4(1.f), vec3(3, 0, -8));
        glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &sphereMat[0][0]);
        sphere.draw();

        window.display();
    }
}