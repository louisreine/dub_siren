#include "daisy_seed.h"
#include "subharmonic.h"
using namespace daisy;
using namespace daisy::seed;

DaisySeed hw;
float volume;
SubharmonicProcessor sub_synth;

enum AdcChannel {
   cutoffKnob = 0,
   volumeKnob,
   attackKnob,
};


void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out, size_t size)
{
	for (size_t i = 0; i < size; i++)
	{
		float sub = sub_synth.Process(in[0][i]);

		out[0][i] = in[0][i];
		out[1][i] = sub;
	}
}

int main(void)
{
	hw.Init();
	hw.SetAudioBlockSize(512); // number of samples handled per callback
	hw.SetAudioSampleRate(SaiHandle::Config::SampleRate::SAI_48KHZ);
	sub_synth.Init(hw.AudioSampleRate());

	AdcChannelConfig adc_cfg;
	adc_cfg.InitMux(A0, 8, D0, D1, D2);
	hw.adc.Init(&adc_cfg, 1);

	hw.adc.Start();

	hw.StartLog(true);
	hw.PrintLine("Hello World !");
	hw.StartAudio(AudioCallback);

	while(1) {
		System::Delay(250);

        hw.Print("Input 1: %d", hw.adc.GetMux(0, 0));
        hw.Print("  ");

        hw.Print("Input 2: %d", hw.adc.GetMux(0, 1));
        hw.Print("  ");

        hw.Print("Input 3: %d", hw.adc.GetMux(0, 2));
        hw.Print("  ");

        hw.Print("Input 4: %d", hw.adc.GetMux(0, 3));
        hw.Print("  ");

        hw.Print("Input 5: %d", hw.adc.GetMux(0, 4));
        hw.Print("  ");

        hw.Print("Input 6: %d", hw.adc.GetMux(0, 5));
        hw.Print("  ");

        hw.Print("Input 7: %d", hw.adc.GetMux(0, 6));
        hw.Print("  ");

        hw.PrintLine("Input 8: %d", hw.adc.GetMux(0, 7));
    }
}
