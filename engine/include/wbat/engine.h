#pragma once 

#include <cstddef>

namespace wbat
{
	class Engine
	{
		public:
			void process(
					const float* const* inputs,
					float* const* outputs,
					std::size_t numChannels,
					std::size_t numSamples

				    ) noexcept;
	};
}
