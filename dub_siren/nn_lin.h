#pragma once

#include <math.h>
#include "lr_filter.h"

class DoubleSoftClipper {
    public:
        DoubleSoftClipper() {}
        ~DoubleSoftClipper() {}

        void Init() {}
        
        float u(float in) 
        {
            if (in > 0.f)
            {
                return in - 0.5f;
            }

            if (in < 0.f)
            {
                return in + 0.5f;
            }
            return 0.f;
        };

        float Process(float in)
        {
            float u_x = u(in);

            if (u_x >= 1.f) 
            {
                return 1.f;
            }
            else if (u_x <= -1.f)
            {
                return -1.f;
            }
            else if (0.f < u_x && u_x < 1.f)
            {
                return 0.75f * (u_x - pow(u_x, 3.f) / 3.f + 0.5f);
            }
            else 
            {
                return 0.75f * (u_x - pow(u_x, 3.f) / 3.f - 0.5f);
            }
            

        }

};

class TapeDrouptOut {
    public:
        TapeDrouptOut() {}
        ~TapeDrouptOut() {}

        void Init(){}
        void Seta(float a) {
            _a = a;
            _B = sqrtf(powf(a, 3.f) / 3.f);
            _int_value = powf(_B/a, 3.f);
        }
        float Process(float in) 
        {
            if (in < - _B)
            {
                return in + _B - _int_value;
            }
            else if (in < _B)
            {
                return in - _B + _int_value;
            }
            else 
            {
                return powf(in / _a, 3);
            }
        }

    private:
        float _a;
        float _B;
        float _int_value;
};