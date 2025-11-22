// JSONLoader.cpp
#include "JSONLoader.h"
#include "ModelFactory.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>

using namespace std;
using namespace glm;

static float to_rad(float d) {
    return glm::radians(d);
}

// «” Œ—«Ã [a,b,c] Ê ÕÊÌ·Â„ ≈·Ï vec3
static vec3 ParseVec3(const std::string& s) {
    float x = 0, y = 0, z = 0;
    sscanf(s.c_str(), " [ %f , %f , %f ] ", &x, &y, &z);
    return vec3(x, y, z);
}

// «” Œ—«Ã ﬁÌ„… —ﬁ„Ì…
static float ParseFloat(const std::string& s) {
    float v = 0;
    sscanf(s.c_str(), "%f", &v);
    return v;
}

vector<shared_ptr<Object3D>> LoadObjectsFromJSON(const string& filename)
{
    ifstream f(filename);
    if (!f.is_open())
        throw runtime_error("Cannot open JSON: " + filename);

    string line;
    vector<shared_ptr<Object3D>> list;

    // «·„ €Ì—«  «· Ì ‰ﬁ—√Â«
    int type = 0;
    vec3 pos, rotDeg, sc, col;

    while (getline(f, line))
    {
        // ≈“«·… «·„”«›« 
        line.erase(remove_if(line.begin(), line.end(), ::isspace), line.end());

        if (line.rfind("\"type\":", 0) == 0) {
            type = stoi(line.substr(7));
        }
        else if (line.rfind("\"position\":", 0) == 0) {
            pos = ParseVec3(line.substr(11));
        }
        else if (line.rfind("\"rotation\":", 0) == 0) {
            rotDeg = ParseVec3(line.substr(11));
        }
        else if (line.rfind("\"scale\":", 0) == 0) {
            sc = ParseVec3(line.substr(8));
        }
        else if (line.rfind("\"color\":", 0) == 0) {
            col = ParseVec3(line.substr(8));
        }
        else if (line.find("},") != string::npos ||
            line.find("}") != string::npos)
        {
            //  ÕÊÌ· rotation ≈·Ï radians
            vec3 rot = vec3(to_rad(rotDeg.x), to_rad(rotDeg.y), to_rad(rotDeg.z));

            // »‰«¡ «·‹ Model ⁄»— Factory
            auto model = ModelFactory::Create(static_cast<ObjectType>(type));

            // ≈‰‘«¡ Ã”„
            list.push_back(make_shared<Object3D>(
                static_cast<ObjectType>(type),
                model,
                pos, rot, sc, col
            ));
        }
    }

    return list;
}
