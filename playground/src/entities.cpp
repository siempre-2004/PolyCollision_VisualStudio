// entities.cpp
#include "entities.hpp"
#include "common.hpp"
#include "raymath.h"

namespace Entities 
{
    void Polygon::update(float dt)
    {
        position = position + velocity *dt;
        rotation += rotationSpeed *dt;

        for (auto& vertex : vertices) 
        {
            Vector2 relativeVertex = vertex - position;               
            vertex = position + Vector2Rotate(relativeVertex, rotation);  
        }
    }

    void Polygon::render() const
    {
        int vertexCount = static_cast<int>(vertices.size());
        for (int i = 0; i < vertexCount; ++i) 
        {
            DrawLineV(vertices[i], vertices[(i + 1) % vertexCount], color);
        }
    }
}
