#pragma once

#include "Modules/ModuleManager.h"

class BackendModule : public IModuleInterface
{
	public:
	
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};