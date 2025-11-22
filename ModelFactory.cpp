// ModelFactory.cpp
#include "ModelFactory.h"
#include <cstdlib>
#include <glm/glm.hpp>
#include <glm/ext/scalar_constants.hpp>

using namespace glm;
using namespace std;

shared_ptr<Model> ModelFactory::Create(ObjectType type) {
    switch (type) {
    case ObjectType::Tetrahedron: return CreateTetrahedron();
    case ObjectType::Cube:        return CreateCube();
    case ObjectType::Sphere:      return CreateSphere();
    default:                      return nullptr;
    }
}

shared_ptr<Model> ModelFactory::CreateTetrahedron() {
    vector<vec3> pos = {
        { 1, 1, 1 },{ 1,-1,-1 },{ -1,1,-1 },
        { 1, 1, 1 },{ 1,-1,-1 },{ -1,-1,1 },
        { 1,-1,-1 },{ -1,1,-1 },{ -1,-1,1 },
        { 1, 1, 1 },{ -1,1,-1 },{ -1,-1,1 }
    };
    vector<vec3> col;
    for (int face = 0; face < 4; ++face) {
        vec3 c;
        if (face == 0) c = { 1,1,1 };
        if (face == 1) c = { 1,0,0 };
        if (face == 2) c = { 0,1,0 };
        if (face == 3) c = { 0,0,1 };
        for (int i = 0;i < 3;++i) col.push_back(c);
    }
    return make_shared<Model>(pos, col);
}

shared_ptr<Model> ModelFactory::CreateCube() {
    vector<vec3> pos = {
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
    vector<vec3> col;
    for (int face = 0; face < 6; ++face) {
        vec3 c;
        if (face == 0) c = { 1,0,0 };
        if (face == 1) c = { 0,1,0 };
        if (face == 2) c = { 0,0,1 };
        if (face == 3) c = { 1,1,0 };
        if (face == 4) c = { 1,0,1 };
        if (face == 5) c = { 0,1,1 };
        for (int i = 0;i < 6;++i) col.push_back(c);
    }
    return make_shared<Model>(pos, col);
}

shared_ptr<Model> ModelFactory::CreateSphere(int stacks, int slices) {
    vector<vec3> positions;
    vector<vec3> colors;
    for (int i = 0; i < stacks; i++) {
        float phi1 = glm::pi<float>() * float(i) / stacks;
        float phi2 = glm::pi<float>() * float(i + 1) / stacks;
        for (int j = 0; j < slices; j++) {
            float theta1 = 2 * glm::pi<float>() * float(j) / slices;
            float theta2 = 2 * glm::pi<float>() * float(j + 1) / slices;

            vec3 p1 = { sin(phi1) * cos(theta1), cos(phi1), sin(phi1) * sin(theta1) };
            vec3 p2 = { sin(phi2) * cos(theta1), cos(phi2), sin(phi2) * sin(theta1) };
            vec3 p3 = { sin(phi2) * cos(theta2), cos(phi2), sin(phi2) * sin(theta2) };
            vec3 p4 = { sin(phi1) * cos(theta2), cos(phi1), sin(phi1) * sin(theta2) };

            positions.push_back(p1); positions.push_back(p2); positions.push_back(p3);
            positions.push_back(p1); positions.push_back(p3); positions.push_back(p4);

            for (int k = 0;k < 6;k++) {
                vec3 c = vec3(float(rand()) / RAND_MAX, float(rand()) / RAND_MAX, float(rand()) / RAND_MAX);
                colors.push_back(c);
            }
        }
    }
    return make_shared<Model>(positions, colors);
}
