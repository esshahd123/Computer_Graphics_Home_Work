// ModelFactory.h
#pragma once
#include <memory>
#include <vector>
#include <glm/glm.hpp>
#include "model.h"
#include "Object3D.h"

// Factory creates shared Model instances for each primitive type.
// The Model constructor used here is assumed: Model(positions, colors)
class ModelFactory {
public:
    static std::shared_ptr<Model> Create(ObjectType type);
private:
    static std::shared_ptr<Model> CreateTetrahedron();
    static std::shared_ptr<Model> CreateCube();
    static std::shared_ptr<Model> CreateSphere(int stacks = 20, int slices = 20);
};
#pragma once
