// JSONLoader.h
#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Object3D.h"

// Loads objects from a very simple JSON format (array of objects).
std::vector<std::shared_ptr<Object3D>> LoadObjectsFromJSON(const std::string& filename);
