// collision.cpp

#include "collision.hpp"

namespace Collision{

    bool overlap(const Polygon& polygon1, const Polygon& polygon2)
    {
        int count1 = polygon1.vertexCount;
        int count2 = polygon2.vertexCount;
        const Vector2* vertices1 = polygon1.vertices; //vertices1 and vertices2 representing two polygons
        const Vector2* vertices2 = polygon2.vertices;

        for (int i = 0; i < count1; ++i){
            Vector2 edge = vertices1[(i+1) % count1] - vertices1[i];
            Vector2 axis = Vector2{-edge.y, edge.x};
            if (is_separated(vertices1, count1, vertices2, count2, axis)){
                return false;
            }
        }

        for (int i = 0; i < count2; ++i){
            Vector2 edge = vertices2[(i+1)% count2] - vertices2[i];
            Vector2 axis = Vector2{-edge.y, edge.x};
            if (is_separated(vertices1, count1, vertices2, count2, axis)){
                return false;
            }
        }

        return true;
    }

    bool is_separated(const Vector2* vertices1, int count1, const Vector2* vertices2, int count2, Vector2 axis)
    {
        axis = Vector2Normalize(axis);//Normalized to  a unit vector

        float min1 = Vector2DotProduct(vertices1[0], axis);
        float max1 = min1;
        for (int i = 1; i < count1; ++i){
            float projection = Vector2DotProduct(vertices1[i], axis);
            if (projection <min1) min1 = projection;
            if (projection > max1) max1 = projection;
        }

        float min2 = Vector2DotProduct(vertices2[0], axis);
        float max2 = min2;
        for (int i = 1; i < count2; ++i){
            float projection = Vector2DotProduct(vertices2[i], axis);
            if (projection <min2) min2 = projection;
            if (projection >max2) max2 = projection;
        }//Check if the two projection ranges are separated
        return max1 < min2 || max2 < min1;
    }

    void Polygon::update(float dt)
    {//Make the polygons bouncing back
        position = position + velocity* dt;
        if (position.x - radius < 0) {  
            position.x = radius;        
            velocity.x *= -1;           
        }else if (position.x + radius > GetScreenWidth()){
            position.x = GetScreenWidth() - radius;
            velocity.x *= -1;
        }

        if (position.y - radius < 0) { 
            position.y = radius;
            velocity.y *= -1;
        }else if (position.y + radius > GetScreenWidth()){
            position.y = GetScreenWidth() - radius;
            velocity.y *= -1;
        }

        for (int i = 0; i < vertexCount; ++i){
            float angle = (2 * PI * i) / vertexCount;//Divide 2? to vertexCount to determine the angular position
            vertices[i] = Vector2{
                static_cast<float>(position.x + cos(angle) * radius * scale),
                static_cast<float>(position.y + sin(angle) * radius * scale)
            };
        }
        if (scaleAnimation.IsPlaying()) {
            scaleAnimation.Update(dt);
            float progress = scaleAnimation.GetProgress();//Show the completion degree of the animation
            scale = 1.0f + progress * (targetScale - 1.0f);//Update the current scale level
            rotation += rotationSpeed * dt;
        }
    }

    void Polygon::render() const
    {
        for (int i = 0; i < vertexCount; ++i){
            Vector2 scaledVertex = position + (vertices[i] - position) * scale;
            DrawLineV(vertices[i], vertices[(i+1)% vertexCount], color);
        }
    }
}

// !Collision
