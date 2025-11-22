// Object3D.h
#pragma once
#include <glm/glm.hpp>
#include <GL/glew.h>
#include <memory>
#include "model.h"

enum class ObjectType { Tetrahedron = 1, Cube = 2, Sphere = 3 };

class Object3D {
public:
    ObjectType type;
    glm::vec3 position;
    glm::vec3 rotation; // radians
    glm::vec3 scale;
    glm::vec3 color;    // optional; Model can ignore if it has per-vertex colors

    std::shared_ptr<Model> model; // shared so multiple objects may share same mesh

    Object3D(ObjectType t,
        std::shared_ptr<Model> m,
        const glm::vec3& pos = glm::vec3(0.0f),
        const glm::vec3& rot = glm::vec3(0.0f),
        const glm::vec3& sc = glm::vec3(1.0f),
        const glm::vec3& col = glm::vec3(1.0f));

    // set model matrix into uniform 'modelMatrixLocation' then draw
    void Draw(GLuint modelMatrixLocation) const;
};
