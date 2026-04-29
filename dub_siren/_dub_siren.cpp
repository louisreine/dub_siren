#include "daisy_seed.h"

using namespace daisy;
using namespace daisy::seed;

DaisySeed hw;
float volume;


void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out, size_t size)
{
	float power = 0.f;
	for (size_t i = 0; i < size; i++)
	{
		power += in[0][i] * in[0][i];
		out[0][i] = in[0][i];
		out[1][i] = in[1][i];
	}
	volume = power / size;
}

int main(void)
{
	hw.Init();
	Led sound_led;
	sound_led.Init(D0, false);

	hw.SetAudioBlockSize(512); // number of samples handled per callback
	hw.SetAudioSampleRate(SaiHandle::Config::SampleRate::SAI_48KHZ);

	hw.StartLog(false);
	hw.PrintLine("Hello World !");
	hw.StartAudio(AudioCallback);

	while(1) {
		hw.PrintLine("I looped %f", volume);
		//Update the led to reflect the set value
		float value = 10.f * volume;
		if (value < 0.4f) {
			value = 0.f;
		}
		sound_led.Set(value);
        sound_led.Update();
		System::Delay(1);
	}
}
