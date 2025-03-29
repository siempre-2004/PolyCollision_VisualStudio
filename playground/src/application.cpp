// application.cpp
#include <cstdlib>
#include <iostream>
#include "application.hpp"
#include <cstdlib>


bool compareColor(Color c1, Color c2) // To check the color using the rgb 
{
    return (c1.r == c2.r && c1.g == c2.g && c1.b == c2.b && c1.a == c2.a);
}

Vector2 GenerateRandomPosition(int screenWidth, int screenHeight) //Randomly generate
{
    float randomX = static_cast<float>(rand()% screenWidth);
    float randomY = static_cast<float>(rand()% screenHeight);
    return Vector2{ randomX, randomY };
}

bool IsPositionValid(const Vector2& newPosition, const std::vector<Collision::Polygon>& polygons, float minDistance) 
{
    for (const auto& polygon : polygons){ //To check the overlapping
        float dx = newPosition.x - polygon.position.x;
        float dy = newPosition.y - polygon.position.y;
        float distance = sqrt(dx*dx + dy*dy);  
        if (distance < minDistance){
            return false;  
        }
    }
    return true;  
}

Vector2 GenerateValidRandomPosition(int screenWidth, int screenHeight, const std::vector<Collision::Polygon>& polygons) 
{
    Vector2 newPosition;
    do{
        newPosition = GenerateRandomPosition(screenWidth, screenHeight);
    }while (!IsPositionValid(newPosition, polygons, 50.0f));  
    return newPosition;
}

void Application::Init(int numPolygons)
{
    polygons.resize(numPolygons);

    for (int i = 0; i < numPolygons; ++i){
        Collision::Polygon& poly = polygons[i];
        int numSides = rand() % 8 + 4;//polygon edges is randomly generated
        poly.vertexCount = numSides;
        poly.vertices = new Vector2[numSides];
        poly.radius = 20.0f; 
        float angleStep = (2*PI) / numSides;  

        for (int j = 0; j < numSides; ++j){
            float angle = j *angleStep;
            poly.vertices[j] = Vector2{ poly.radius*cos(angle), poly.radius* sin(angle) };  
        }
        //Get random position within the window
        poly.position = GenerateRandomPosition(800, 600);
        poly.velocity = Vector2{ static_cast<float>((rand() %100) - 50) * 0.7f,
            static_cast<float>((rand() % 100) - 50) * 0.7f };
        poly.rotationSpeed = 2.0f;
    }
}


void Application::Update(float dt)
{
    for (auto& polygon : polygons) 
    {
        polygon.update(dt);
        std::cout.flush();
        bool collisionDetected = false;

        for (auto& otherPolygon : polygons)
        {
            if (&polygon != &otherPolygon){//Avoid selfcollision detection
                if (Collision::overlap(polygon, otherPolygon)){
                    polygon.color = RED;
                    otherPolygon.color = RED;
                    if (!polygon.scaleAnimation.IsPlaying()) {
                        polygon.scaleAnimation.Start();
                        polygon.targetScale = 1.8f;//During collision, the polygon will scale 1.5 times 
                        polygon.rotationSpeed = 1.8f;
                    }

                    if (!otherPolygon.scaleAnimation.IsPlaying()) {
                        otherPolygon.scaleAnimation.Start();
                        otherPolygon.targetScale = 1.2f;
                        otherPolygon.rotationSpeed = -1.2f;
                    }
                    collisionDetected = true;
                }
            }
        }

        if(IsKeyPressed(KEY_SPACE)) {
            for (auto& otherpolygon : polygons) {
                if (otherpolygon.scaleAnimation.IsPlaying()) {
                    otherpolygon.scaleAnimation.Pause();  
                }
                else {
                    otherpolygon.scaleAnimation.Start();
                }
            }
        }
        if (!collisionDetected){
            polygon.color = NON_COLLIDING_COLOR;
        }
    }
    //Using the space key to check each frame progressing
    if (IsKeyPressed(KEY_SPACE)) {
        for (auto& polygon : polygons) {
            if (polygon.scaleAnimation.IsPlaying()) {
                polygon.scaleAnimation.Pause();
            } else {
                polygon.scaleAnimation.Start();
            }
        }
    }
}

void Application::Render()
{
    for (const auto& polygon : polygons){
        polygon.render();
    }
}

Application::~Application()
{
    for (auto& polygon : polygons){
        delete[] polygon.vertices;
    }
}
