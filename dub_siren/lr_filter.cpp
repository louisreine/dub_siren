#include <math.h>
#include "lr_filter.h"

void LPBiquad::Init(float samplerate) {
    sr_ = samplerate;
    SetCutoff(500.f);
}

void HPBiquad::Init(float samplerate) {
    sr_ = samplerate;
    SetCutoff(500.f);
}

void PKBiquad::Init(float samplerate) {
    sr_ = samplerate;
    SetCutoffAndGain(500.f, 0.f);
}

void LPBiquad::SetCutoff(float cutoff) {
    cutoff_ = cutoff;
    float Q = 1./sqrt(2.f);
    float pi = 3.14159265359f;

    // RBJ lowpass biquad design
    float w0 = 2.0f * pi * cutoff_ / sr_;
    float cos_w0 = cosf(w0);
    float sin_w0 = sinf(w0);
    float alpha = sin_w0 / (2.0f * Q);

    float b0 = (1.0f - cos_w0) * 0.5f;
    float b1 = 1.0f - cos_w0;
    float b2 = (1.0f - cos_w0) * 0.5f;
    float a0 = 1.0f + alpha;
    float a1 = -2.0f * cos_w0;
    float a2 = 1.0f - alpha;

    // Normalize (important!)
    b0 /= a0;
    b1 /= a0;
    b2 /= a0;
    a1 /= a0;
    a2 /= a0;

    b0_ = b0;
    b1_ = b1;
    b2_ = b2;
    a0_ = a0;
    a1_ = a1;
    a2_ = a2; 

}

void HPBiquad::SetCutoff(float cutoff) {
    cutoff_ = cutoff;
    float Q = 1./sqrt(2.f);
    float pi = 3.14159265359f;

    // RBJ lowpass biquad design
    float w0 = 2.0f * pi * cutoff_ / sr_;
    float cos_w0 = cosf(w0);
    float sin_w0 = sinf(w0);
    float alpha = sin_w0 / (2.0f * Q);

    float b0 =  (1.0f + cos_w0) * 0.5f;
    float b1 = -(1.0f + cos_w0);
    float b2 = (1.0f + cos_w0) * 0.5f;
    float a0 = 1.0f + alpha;
    float a1 = -2.0f * cos_w0;
    float a2 = 1.0f - alpha;

    // Normalize (important!)
    b0 /= a0;
    b1 /= a0;
    b2 /= a0;
    a1 /= a0;
    a2 /= a0;

    b0_ = b0;
    b1_ = b1;
    b2_ = b2;
    a0_ = a0;
    a1_ = a1;
    a2_ = a2; 

}

void PKBiquad::SetCutoffAndGain(float cutoff, float dB) {
    cutoff_ = cutoff;
    dB_ = dB;
    float Q = 1./sqrt(2.f);
    float pi = 3.14159265359f;

    // RBJ lowpass biquad design
    float w0 = 2.0f * pi * cutoff_ / sr_;
    float cos_w0 = cosf(w0);
    float sin_w0 = sinf(w0);
    float alpha = sin_w0 / (2.0f * Q);
    float A = pow(10.f, dB / 40.f);

    float b0 = 1.0f + alpha * A;
    float b1 = -2.0f * cos_w0;
    float b2 = 1.0f - alpha * A;
    float a0 = 1 + alpha / A;
    float a1 = -2.0f * cos_w0;
    float a2 = 1 - alpha / A;

    // Normalize (important!)
    b0 /= a0;
    b1 /= a0;
    b2 /= a0;
    a1 /= a0;
    a2 /= a0;

    b0_ = b0;
    b1_ = b1;
    b2_ = b2;
    a0_ = a0;
    a1_ = a1;
    a2_ = a2; 

}

float LPBiquad::Process(float in)
{
    float xn, yn;
    float a1 = a1_, a2 = a2_;
    float b0 = b0_, b1 = b1_, b2 = b2_;
    float xnm1 = xnm1_, xnm2 = xnm2_, ynm1 = ynm1_, ynm2 = ynm2_;

    xn   = in;
    yn   = b0 * xn + b1 * xnm1 + b2 * xnm2 - a1 * ynm1 - a2 * ynm2;
    xnm2 = xnm1;
    xnm1 = xn;
    ynm2 = ynm1;
    ynm1 = yn;

    xnm1_ = xnm1;
    xnm2_ = xnm2;
    ynm1_ = ynm1;
    ynm2_ = ynm2;

    return yn;
}

float HPBiquad::Process(float in)
{
    float xn, yn;
    float a1 = a1_, a2 = a2_;
    float b0 = b0_, b1 = b1_, b2 = b2_;
    float xnm1 = xnm1_, xnm2 = xnm2_, ynm1 = ynm1_, ynm2 = ynm2_;

    xn   = in;
    yn   = b0 * xn + b1 * xnm1 + b2 * xnm2 - a1 * ynm1 - a2 * ynm2;
    xnm2 = xnm1;
    xnm1 = xn;
    ynm2 = ynm1;
    ynm1 = yn;

    xnm1_ = xnm1;
    xnm2_ = xnm2;
    ynm1_ = ynm1;
    ynm2_ = ynm2;

    return yn;
}


void TenBandGEQ::Init(float sample_rate) 
{
    for (size_t i = 0; i < 10; i++)
    {
        GEQ[i].Init(sample_rate);
        GEQ[i].SetCutoffAndGain(cuttoffs_[i], 0.f);
    }
}

float TenBandGEQ::Process(float in)
{
    float out = 0.f;
    for (size_t i = 0; i < 10; i++)
    {
        out += GEQ[i].Process(in);
    }
    return out / 10.f;
}

void TenBandGEQ::SetGain(int index_band, float dB)
{
    GEQ[index_band].SetCutoffAndGain(cuttoffs_[index_band], dB);
    
}
