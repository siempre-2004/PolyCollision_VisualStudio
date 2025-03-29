// entities.hpp
#pragma once

#include "raylib.h"
#include <vector>

namespace Entities 
{
    struct Polygon 
    {
        std::vector<Vector2> vertices;  
        Color color;                    
        Vector2 position;               
        Vector2 velocity;               
        float rotation;                 
        float rotationSpeed;           
        float radius;

        void update(float dt);          
        void render() const;            
    };
}


