#include "processor.h"
#include "cids.h"

#include <cstring>
#include <algorithm>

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


		engine.process(
				input.channelBuffers32,
				output.channelBuffers32,
				channels,
				static_cast<std::size_t>(data.numSamples)
			      );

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
