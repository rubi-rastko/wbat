#pragma once

#include "public.sdk/source/vst/vstaudioeffect.h"
#include "wbat/engine.h"

namespace PassThrough {
	class Processor : public Steinberg::Vst::AudioEffect
	{
		public:
			Processor();
			static Steinberg::FUnknown* createInstance(void* context);

			Steinberg::tresult PLUGIN_API initialize(
					Steinberg::FUnknown* context
					) SMTG_OVERRIDE;
			Steinberg::tresult PLUGIN_API process(
					Steinberg::Vst::ProcessData& data
					) SMTG_OVERRIDE;
			Steinberg::tresult PLUGIN_API setActive(
					Steinberg::TBool state
					) SMTG_OVERRIDE;

		private:
			wbat::Engine engine;
	};
}
