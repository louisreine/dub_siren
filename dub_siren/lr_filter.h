#include <stdint.h>

class HPBiquad {

    public:
    HPBiquad() {}
    ~HPBiquad() {}
    /** Initializes the biquad module.
        \param sample_rate - The sample rate of the audio engine being run. 
    */
    void Init(float sample_rate);


    /** Filters the input signal
        \return filtered output
    */
    float Process(float in);

    /** Sets filter cutoff in Hz
        \param cutoff : Set filter cutoff.
    */
    void SetCutoff(float cutoff);

  private:
    float sr_, cutoff_, res_, b0_, b1_, b2_, a0_, a1_, a2_,
        two_pi_d_sr_, xnm1_, xnm2_, ynm1_, ynm2_;
    void Reset();

};

class LPBiquad
{
  public:
    LPBiquad() {}
    ~LPBiquad() {}
    /** Initializes the biquad module.
        \param sample_rate - The sample rate of the audio engine being run. 
    */
    void Init(float sample_rate);


    /** Filters the input signal
        \return filtered output
    */
    float Process(float in);

    /** Sets filter cutoff in Hz
        \param cutoff : Set filter cutoff.
    */
    void SetCutoff(float cutoff);

  private:
    float sr_, cutoff_, res_, b0_, b1_, b2_, a0_, a1_, a2_,
        two_pi_d_sr_, xnm1_, xnm2_, ynm1_, ynm2_;
    void Reset();
};

class PKBiquad
{
  public:
    PKBiquad() {}
    ~PKBiquad() {}
    /** Initializes the biquad module.
        \param sample_rate - The sample rate of the audio engine being run. 
    */
    void Init(float sample_rate);


    /** Filters the input signal
        \return filtered output
    */
    float Process(float in);

    /** Sets filter cutoff in Hz and gain in dB
        \param cutoff : Set filter cutoff.
        \param dB : Set filter gain.
    */
   
    void SetCutoffAndGain(float cutoff, float dB);


  private:
    float sr_, cutoff_, dB_, res_, b0_, b1_, b2_, a0_, a1_, a2_,
        two_pi_d_sr_, xnm1_, xnm2_, ynm1_, ynm2_, A_;
    void Reset();
};


class TenBandGEQ
{
  public:
    TenBandGEQ() {}
    ~TenBandGEQ() {}
    /** Initializes the biquad module.
        \param sample_rate - The sample rate of the audio engine being run. 
    */
    void Init(float sample_rate);


    /** Filters the input signal
        \return filtered output
    */
    float Process(float in);
   

    void SetGain(int index_band, float dB);


  private:
    PKBiquad GEQ[10];
    float cuttoffs_[10] {31.25f, 62.5f, 125.f, 250.f, 500.f, 1000.f, 2000.f, 4000.f, 8000.f, 16000.f};
    void Reset();
};