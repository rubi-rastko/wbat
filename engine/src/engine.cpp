#include "wbat/engine.h"

#include <algorithm>

namespace wbat
{
	void Engine::process(
			const float* const* inputs,
			float* const* outputs,
			std::size_t numChannels,
			std::size_t numSamples
			) noexcept {
		for (std::size_t channel = 0; channel < numChannels; ++channel) {
			if (!outputs[channel]) {
				std::copy_n(
						inputs[channel],
						numSamples,
						outputs[channel]
					   );
			}
			else {
				std::fill_n(outputs[channel], numSamples, 0.0f);
			}
		}
	}
}
