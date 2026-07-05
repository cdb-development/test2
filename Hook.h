#pragma once

#ifndef HOOK_H
#define HOOK_H

#include "../Imports.h"

class Hook {
private:

	uintptr_t Address;
	uintptr_t* OriginalVTable;
	uintptr_t* AllocatedVTable;
	int Size;

	uintptr_t LastHookedFunctionAddress;
	int LastHookedFunctionIndex;

public:

	Hook();

	static bool ValidPointer(uintptr_t Pointer);

	bool Initialize(void* Address);

	template <typename OriginalType>
	inline void Insert(void* HookFunction, int Index, OriginalType* OutOriginalFunction)
	{
		if (Index < this->Size) //Check if index is even inside the VTable
		{
			void* OriginalFunction = (void*)this->OriginalVTable[Index];
			if (OriginalFunction != HookFunction) //Function isn't already contained in fake VTable
			{
				*OutOriginalFunction = OriginalType(OriginalFunction);

				this->AllocatedVTable[Index] = uintptr_t(HookFunction);

				this->LastHookedFunctionAddress = uintptr_t(HookFunction);
				this->LastHookedFunctionIndex = Index;
			}
		}
	}

	void SwapContext();

	static uintptr_t Native(void* object, void* out_func);

};

#endif // !HOOK_H

 