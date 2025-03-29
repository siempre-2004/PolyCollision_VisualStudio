// application.hpp

#pragma once

#include "common.hpp"
#include "collision.hpp"
#include <vector>
#include "entities.hpp"
#include "animation.h"

class Application
{
public:
    std::vector<Collision::Polygon> polygons;

    void Init(int numPolygons);
    void Update(float dt);
    void Render();
    ~Application();
};