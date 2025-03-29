#pragma once
#pragma once
#include <vector>

class Animation {
public:
    Animation(float duration, bool looping = false); 

    void Start();             
    void Pause();                       
    void Update(float deltaTime); 
    float GetProgress() const; 
    bool IsPlaying() const;     

private:
    float duration;           
    float currentTime;        
    bool looping;             
    bool playing;             
};

