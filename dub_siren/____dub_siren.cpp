#include "daisy_seed.h"
#include "daisysp.h"

using namespace daisy;
using namespace daisysp;
using namespace daisy::seed;

DaisySeed hw;
ReverbSc reverb;

void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out, size_t size)
{
	for (size_t i = 0; i < size; i++)
	{
		// out[0][i] = in[0][i];
		// out[1][i] = in[1][i];
		float wetl, wetr;
		reverb.Process(in[0][i], in[1][i], &wetl, &wetr);
		out[0][i] = wetl * 0.5f + in[0][i]*0.5f;
		out[1][i] = wetr * 0.5f + in[0][i]*0.5f;
	}
}

int main(void)
{
	hw.Init();
	const int num_adc_channels = 2;
	AdcChannelConfig my_adc_config[num_adc_channels];
	my_adc_config[0].InitSingle(A4);
	my_adc_config[1].InitSingle(A5);
	hw.adc.Init(my_adc_config, num_adc_channels);
	hw.adc.Start();

	hw.SetAudioBlockSize(4); // number of samples handled per callback
	hw.SetAudioSampleRate(SaiHandle::Config::SampleRate::SAI_48KHZ);
	reverb.Init(hw.AudioSampleRate()) ;
	reverb.SetFeedback(0.99f);
	reverb.SetLpFreq(2000.f);

	hw.StartLog(false);
	hw.PrintLine("Hello World !");

	hw.StartAudio(AudioCallback);
	while(1) {
		float feedback_knob_value = hw.adc.GetFloat(0);
		float lp_knob_value = hw.adc.GetFloat(1) * 4000.f;
		reverb.SetFeedback(feedback_knob_value);
		reverb.SetLpFreq(lp_knob_value);
		hw.PrintLine("feedback_knob_value : %f", feedback_knob_value);
		hw.PrintLine("lp_knob_value : %f", lp_knob_value);
		System::Delay(500);
	}
}
