#include "controller.h"

using namespace Steinberg;
using namespace Steinberg::Vst;

namespace PassThrough
{
	FUnknown* Controller::createInstance(void*)
	{
		return static_cast<IEditController*>(new Controller());

	}

	tresult PLUGIN_API Controller::initialize(FUnknown* context)
	{
		return EditController::initialize(context);
	}

}
