#include "ProcessEvent.h"

void ProcessEventHK(void* object, void* UFunction, void* Params) {

	auto ProcessEventOrig = reinterpret_cast<void(*)(void*, void*, void*)>(MovementProcessEventOrigHK);
	auto FuncName = UKismetSystemLibrary::GetDisplayName((UObject*)UFunction);


	ProcessEventOrig(object, UFunction, Params);
}
