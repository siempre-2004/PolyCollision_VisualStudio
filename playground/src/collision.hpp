// collision.hpp

#pragma once

#include "raylib.h"
#include "common.hpp"
#include "entities.hpp"
#include "animation.h"

namespace Collision 
{
    struct Polygon 
    {
        Vector2* vertices;
        int vertexCount;
        Color color;
        Vector2 position;
        Vector2 velocity;
        Vector2 originalVelocity;
        float rotation;
        float rotationSpeed;
        float radius;
        bool animationActive = false;
        float animationTime = 0.5f;
        float animationProgress = 0.0f;
        float scale = 1.0f;
        float targetScale = 0.5f;
        Animation scaleAnimation;

        Polygon()
            : vertices(nullptr), vertexCount(0), color(WHITE),  
            position({ 0, 0 }), velocity({ 0, 0 }), originalVelocity({ 0, 0 }), 
            rotation(0.0f), rotationSpeed(0.0f), radius(10.0f),            
            animationActive(false), animationTime(0.5f), animationProgress(0.0f),
            scale(1.0f), targetScale(1.5f), scaleAnimation(0.5f, false)   
        {}
        void startAnimation(float duration) {
            animationActive = true;
            animationProgress = 0.0f; 
            animationTime = duration;
        }
        void update(float dt);
        void render() const;
    };

    bool overlap(const Polygon& polygon1, const Polygon& polygon2);
    bool is_separated(const Vector2* vertices1, int count1, const Vector2* vertices2, int count2, Vector2 axis);
} 
