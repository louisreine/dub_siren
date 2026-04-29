#include <cmath>
#include "lr_filter.h"
/** Simple peak level detector */
class LevelDetector
{
public:
    LevelDetector() {}
    ~LevelDetector() {}

    void Init(float sr) {fs = sr;}
    void setAttack (float attMs);
    void setRelease (float relMs);
    void reset ();

    inline float processSample (float x)
    {
        if (fabs (x) > levelEst)
            levelEst += b0_a * (fabs (x) - levelEst);
        else
            levelEst += b0_r * (fabs (x) - levelEst);

        return levelEst;
    } 

private:
    float attackMs = 1.0f;
    float a1_a = 0.0f;
    float b0_a = 1.0f;

    float releaseMs = 50.0f;
    float a1_r = 0.0f;
    float b0_r = 1.0f;

    float levelEst = 0.0f;
    float fs;

};

void LevelDetector::setAttack (float attMs)
{
    if (attMs != attackMs)
    {
        attackMs = attMs;
        a1_a = expf (-1.0f / (fs * attackMs / 1000.0f));
        b0_a = 1.0f - a1_a;
    }
}

void LevelDetector::setRelease (float relMs)
{
    if (relMs != releaseMs)
    {
        releaseMs = relMs;
        a1_r = expf (-1.0f / (fs * releaseMs / 1000.0f));
        b0_r = 1.0f - a1_r;
    }
}

void LevelDetector::reset ()
{
    levelEst = 0.0f;
    setAttack (attackMs);
    setRelease (releaseMs);
}


class SubharmonicProcessor
{
public:
    SubharmonicProcessor() {}
    
    void Init(float sr) {
        detector.Init(sr); 
        dc_blocker.Init(sr);
        dc_blocker.SetCutoff(20.f);
        setFreqCutoff(100.f);
        reset();

    }

    void reset ()
    {
        rising = true;
        switchCount = 0;
        output = 1.0f;
        last_in = 0.0f;

        detector.reset();
    }

    void setDetector (float attackMs, float releaseMs)
    {
        detector.setAttack (attackMs);
        detector.setRelease (releaseMs);
    }

    void setFreqCutoff (float frequency)
    {
        preEq.SetCutoff(frequency);
        postEq.SetCutoff(frequency);
    }

    inline float Process (float input)
    {

        input = dc_blocker.Process(input);
        input = preEq.Process(input);

        float level = detector.processSample (input);

        if (rising == true && input < last_in)
        {
            switchCount++;
            rising = false;
        }
        else if (rising == false && input > last_in)
        {
            switchCount++;
            rising = true;
        }

        if (switchCount == 2)
        {
            output *= -1.0f;
            switchCount = 0;
        }

        last_in = input;
        float out = postEq.Process(output * level);
        return  out * sideGain;
    }

private:
    bool rising = true;
    int switchCount = 0;
    float output = 1.0f;
    float last_in = 0.0f;

    float sideGain = 1.0f;
    
    HPBiquad dc_blocker;
    LPBiquad preEq;
    LPBiquad postEq;

    LevelDetector detector;
};
