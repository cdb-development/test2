#include "Hook.h"

Hook::Hook() { }

bool Hook::ValidPointer(uintptr_t Pointer)
{
	return Pointer && (Pointer >= 0x10000) && (Pointer < 0xF000000000000);
}

bool Hook::Initialize(void* Address)
{
	if (!Address) return false;

	this->Address = uintptr_t(Address);
	this->OriginalVTable = *(uintptr_t**)(Address);

	if (this->LastHookedFunctionAddress && this->LastHookedFunctionIndex)
	{
		if (this->LastHookedFunctionAddress == this->OriginalVTable[this->LastHookedFunctionIndex])
		{
			return false;
		}
	}

	this->Size = 0;

	while (Hook::ValidPointer(this->OriginalVTable[this->Size]))
	{
		this->Size += 1;
	}

	this->AllocatedVTable = reinterpret_cast<uintptr_t*>(_malloc(this->Size * 8));

	for (int i = 0; i < this->Size; i++)
	{
		this->AllocatedVTable[i] = this->OriginalVTable[i];
	}

	return true;
}

void Hook::SwapContext()
{
	*(uintptr_t**)(this->Address) = this->AllocatedVTable;
}

uintptr_t Hook::Native(void* object, void* out_func) {
	auto orig = MemUtils::read<uintptr_t>((uintptr_t)object + Offsets::NativeFuncAddr);
 	MemUtils::write<void*>((uintptr_t)object + Offsets::NativeFuncAddr, out_func);
	return orig;
}