#include "daisy_seed.h"
#include "lr_filter.h"

using namespace daisy;
using namespace daisy::seed;

//TimerHandle time_handler;
Led sound_led;
DaisySeed hw;
LPBiquad lpbq1;
LPBiquad lpbq2;
HPBiquad hpbq1;
HPBiquad hpbq2;

float volume_low;
float volume_high;
float last_lpf;

void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out, size_t size)
{
	float power_lpf = 0.f;
	for (size_t i = 0; i < size; i++)
	{
		// out[0][i] = in[0][i];
		// out[1][i] = in[1][i];
		
		float lpf, hpf;

		hpf = hpbq1.Process(in[0][i]);
		hpf = hpbq2.Process(hpf);

		lpf = lpbq1.Process(in[0][i]);
		lpf = lpbq2.Process(lpf);

		out[0][i] = volume_low * lpf + volume_high * hpf;
		out[1][i] = volume_low * lpf + volume_high * hpf;

		power_lpf += (volume_low * lpf) * (volume_low * lpf);

	}

	last_lpf = (power_lpf + last_lpf)/2.f;
}

// void SetLedBrightness(void *data){
	
// 	sound_led.Update();
// 	hw.PrintLine("LED Brightness : %f", last_lpf);
// }	

int main(void)
{
	hw.Init();
	// TimerHandle::Config cfg;
	// cfg.periph         = TimerHandle::Config::Peripheral::TIM_2; // choose hardware timer
    // cfg.dir            = TimerHandle::Config::CounterDir::UP;
    // cfg.enable_irq     = true;
    // cfg.period         = 1000 - 1;  // auto-reload value
	// time_handler.Init(cfg);
	// time_handler.SetCallback(SetLedBrightness);
	const int num_adc_channels = 3;
	AdcChannelConfig my_adc_config[num_adc_channels];
	my_adc_config[0].InitSingle(A3);
	my_adc_config[1].InitSingle(A4);
	my_adc_config[2].InitSingle(A5);
	hw.adc.Init(my_adc_config, num_adc_channels);
	sound_led.Init(D0, false);
	hw.adc.Start();



	hw.SetAudioBlockSize(4); // number of samples handled per callback
	hw.SetAudioSampleRate(SaiHandle::Config::SampleRate::SAI_48KHZ);

	hpbq1.Init(hw.AudioSampleRate()) ;
	hpbq2.Init(hw.AudioSampleRate()) ;
	lpbq1.Init(hw.AudioSampleRate()) ;
	lpbq2.Init(hw.AudioSampleRate()) ;

	hw.StartLog(false);
	hw.PrintLine("Hello World !");


	hw.StartAudio(AudioCallback);
	//time_handler.Start();
	while(1) {
		//float feedback_knob_value = hw.adc.GetFloat(0);
		float frequency_knob = (1.f - hw.adc.GetFloat(1)) * 2000.f + 200.f;
		volume_low = 1.f - hw.adc.GetFloat(2);
		volume_high = 1.f - hw.adc.GetFloat(0);

		hpbq1.SetCutoff(frequency_knob);
		hpbq2.SetCutoff(frequency_knob);
		lpbq1.SetCutoff(frequency_knob);
		lpbq2.SetCutoff(frequency_knob);

		//hw.PrintLine("frequency_knob : %f", frequency_knob);
		//hw.PrintLine("volume_low : %f", volume_low);
		//hw.PrintLine("volume_high : %f", volume_high);
		float value = 10.f * last_lpf;
		if (value < 0.4f) {
			value = 0.f;
		}
		sound_led.Set(value);
		sound_led.Update();
		hw.PrintLine("last_lpf : %f", value);
		System::Delay(1.);
	}
}
