#pragma once

#include "public.sdk/source/vst/vsteditcontroller.h"

namespace PassThrough 
{
	class Controller : public Steinberg::Vst::EditController
	{
		public:
			static Steinberg::FUnknown* createInstance(void* context);

			Steinberg::tresult PLUGIN_API initialize(
					Steinberg::FUnknown* context
					) SMTG_OVERRIDE;
	};
}
