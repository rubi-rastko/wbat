#include "processor.h"
#include "cids.h"

#include <cstring>

using namespace Steinberg;
using namespace Steinberg::Vst;

namespace PassThrough
{
	Processor::Processor() {
		setControllerClass(ControllerUID);
	}

	FUnknown* Processor::createInstance(void*) {
		return static_cast<IAudioProcessor*>(new Processor());
	}

	tresult PLUGIN_API Processor::initialize(FUnknown* context)
	{
		tresult result = AudioEffect::initialize(context);

		if (result != kResultOk)
			return result;

		addAudioInput(STR16("Audio Input"), SpeakerArr::kStereo);
		addAudioOutput(STR16("Audio Output"), SpeakerArr::kStereo);

		return kResultOk;
	}

	tresult PLUGIN_API Processor::process(ProcessData& data)
	{
		if (data.numInputs < 1 || data.numOutputs < 1 ||
				!data.inputs || !data.outputs)
			return kResultOk;
		if (data.numSamples <= 0)
			return kResultOk;
		if (data.symbolicSampleSize != kSample32)
			return kResultOk;

		AudioBusBuffers& input = data.inputs[0];
		AudioBusBuffers& output = data.outputs[0];

		const int32 channels = 
			input.numChannels < output.numChannels
			? input.numChannels
			: output.numChannels;

		for (int32 ch = 0; ch < channels; ++ch) {
			float* src = input.channelBuffers32[ch];
			float* dst = output.channelBuffers32[ch];

			if (src && dst && src != dst)
				std::memcpy(dst, src, data.numSamples * sizeof(float));
		}

		for (int32 ch = channels; ch < output.numChannels; ++ch) {
			float* dst = output.channelBuffers32[ch];

			if (dst) {
				std::memset(dst, 0, data.numSamples * sizeof(float));
			}
		}

		output.silenceFlags = input.silenceFlags;





		return kResultOk;

	}

	tresult PLUGIN_API Processor::setActive(TBool state) {
		return AudioEffect::setActive(state);
	}
}
