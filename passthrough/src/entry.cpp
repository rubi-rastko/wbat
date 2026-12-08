#include "processor.h"
#include "controller.h"
#include "cids.h"
#include "version.h"

#include "public.sdk/source/main/pluginfactory.h"

// #define stringPluginName "PassThrough"
//
//

using namespace PassThrough;

BEGIN_FACTORY_DEF (
	stringCompanyName,
		stringCompanyWeb,
		stringCompanyEmail
		)

DEF_CLASS2 (
	INLINE_UID_FROM_FUID(ProcessorUID),
		PClassInfo::kManyInstances,
		kVstAudioEffectClass,
		stringPluginName,
		Vst::kDistributable,
		"Fx",
		//Vst::PlugType::kFx,
		FULL_VERSION_STR,
		kVstVersionString,
		Processor::createInstance
	   )

DEF_CLASS2 (
		INLINE_UID_FROM_FUID(ControllerUID),
		PClassInfo::kManyInstances,
		kVstComponentControllerClass,
		stringPluginName  " Controller",
		0,
		"",
		FULL_VERSION_STR,
		kVstVersionString,
		Controller::createInstance
	   )


END_FACTORY
