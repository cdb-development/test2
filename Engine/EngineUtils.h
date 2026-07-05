namespace EngineUtils {
	template<class T>
	class TArray
	{
	protected:
		T* Data;
		__int32 NumElements;
		__int32 MaxElements;

	public:

		inline TArray()
			:NumElements(0), MaxElements(0), Data(nullptr)
		{
		}

		inline TArray( __int32 Size)
			: NumElements(0), MaxElements(Size), Data(reinterpret_cast<T*>(_malloc(sizeof(T)* Size)))
		{
		}

		inline T& operator[]( __int32 Index)
		{
			return Data[Index];
		}
		inline const T& operator[]( __int32 Index) const
		{
			return Data[Index];
		}

		inline  __int32 Num()
		{
			return NumElements;
		}

		inline  __int32 Max()
		{
			return MaxElements;
		}

		inline  __int32 GetSlack()
		{
			return MaxElements - NumElements;
		}

		inline bool IsValid()
		{
			return Data != nullptr;
		}

		inline bool IsValidIndex( __int32 Index)
		{
			return Index >= 0 && Index < NumElements;
		}

		inline void ResetNum()
		{
			NumElements = 0;
		}
	};

	class FString : public TArray<wchar_t>
	{
	public:
		inline FString() = default;

		using TArray::TArray;

		inline FString(const wchar_t* WChar)
		{
			MaxElements = NumElements = *WChar ? m_wcslen(WChar) + 1 : 0;

			if (NumElements)
			{
				Data = const_cast<wchar_t*>(WChar);
			}
		}

		inline FString(const wchar_t* Other, int Size)
		{

			MaxElements = NumElements = Size;

			if (this->NumElements)
			{
				this->Data = const_cast<wchar_t*>(Other);
			}
		};

		inline wchar_t* c_str()
		{
			return this->Data;
		}

		inline int Size()
		{
			return this->NumElements;
		}

		inline FString operator=(const wchar_t*&& Other)
		{
			return FString(Other);
		}

	};

 

	/*class FName {
	public:
		uint32_t Index;
		uint32_t Number;

		std::string GetName()
		{
			auto entry = NamePoolData->GetEntry(Index);
			auto name = entry->String();
			if (Number > 0)
			{
				name += '_' + std::to_string(Number);
			}
			auto pos = name.rfind('/');
			if (pos != std::string::npos)
			{
				name = name.substr(pos + 1);
			}
			return name;
		}
	};*/

	struct FNameEntryHeader final
	{
	public:
		uint16_t                                        bIsWide : 1;                                       // 0x0000(0x0002)(BitIndex: 0x00, PropSize: 0x0002 (NOT AUTO-GENERATED PROPERTY))
		uint16_t                                        Len : 15;                                          // 0x0000(0x0002)(BitIndex: 0x01, PropSize: 0x0002 (NOT AUTO-GENERATED PROPERTY))
	};
 
	union FStringData final
	{
	public:
		char                                          AnsiName[0x400];                                   // 0x0000(0x0001)(NOT AUTO-GENERATED PROPERTY)
		wchar_t                                       WideName[0x400];                                   // 0x0000(0x0002)(NOT AUTO-GENERATED PROPERTY)
	};

	struct FNameEntry final
	{
	public:
		uint8_t                                         Pad_0[0x4];                                        // 0x0000(0x0004)(Fixing Size After Last Property [ Dumper-7 ])
		struct FNameEntryHeader                       Header;                                            // 0x0004(0x0002)(NOT AUTO-GENERATED PROPERTY)
		union FStringData                             Name;                                              // 0x0006(0x0800)(NOT AUTO-GENERATED PROPERTY)

	public:
		bool IsWide() const
		{

			if (!this)
				return false;

			return Header.bIsWide;
		}

		const char* GetChars() {

			if (IsWide())
				return _("");

			return Name.AnsiName;
		}

		const wchar_t* GetWchars()
		{

			if (!IsWide())
				return _(L"");

			return Name.WideName;
		}

	};

	class FNamePool
	{
	public:
		static constexpr uint32_t                       FNameEntryStride = 0x0004;                         // 0x0000(0x0004)(NOT AUTO-GENERATED PROPERTY)
		static constexpr uint32_t                       FNameBlockOffsetBits = 0x0010;                     // 0x0000(0x0004)(NOT AUTO-GENERATED PROPERTY)
		static constexpr uint32_t                       FNameBlockOffsets = 1 << FNameBlockOffsetBits;     // 0x0000(0x0004)(NOT AUTO-GENERATED PROPERTY)

		uint8_t                                         Pad_0[0x8];                                        // 0x0000(0x0008)(Fixing Size After Last Property [ Dumper-7 ])
		uint32_t                                        CurrentBlock;                                      // 0x0008(0x0004)(NOT AUTO-GENERATED PROPERTY)
		uint32_t                                        CurrentByteCursor;                                 // 0x000C(0x0008)(NOT AUTO-GENERATED PROPERTY)
		uint8_t* Blocks[0x2000];                                    // 0x0010(0x10000)(NOT AUTO-GENERATED PROPERTY)

	public:
		bool IsValidIndex(uint32_t Index, uint32_t ChunkIdx, uint32_t InChunkIdx) const
		{

			if (!this)
				return false;

			return ChunkIdx <= CurrentBlock && !(ChunkIdx == CurrentBlock && InChunkIdx > CurrentByteCursor);
		}

		FNameEntry* GetEntryByIndex(uint32_t Index) const
		{

			const uint32_t ChunkIdx = Index >> FNameBlockOffsetBits;
			const uint32_t InChunk = (Index & (FNameBlockOffsets - 1));

			if (!IsValidIndex(Index, ChunkIdx, InChunk))
				return nullptr;

			return reinterpret_cast<FNameEntry*>(Blocks[ChunkIdx] + (InChunk * FNameEntryStride));
		}
	};

	class FName
	{
	public:
		
		uint32_t                                         ComparisonIndex;                                   // 0x0000(0x0004)(NOT AUTO-GENERATED PROPERTY)
		uint32_t                                        Number;                                            // 0x0004(0x0004)(NOT AUTO-GENERATED PROPERTY)
		uint32_t                                         DisplayIndex;                                      // 0x0008(0x0004)(NOT AUTO-GENERATED PROPERTY)

		uint32_t GetDisplayIndex() const
		{
			return DisplayIndex;
		}

		const char* GetANSI() {

			if (!this)
				return _("");

			return GetGNames()->GetEntryByIndex(GetDisplayIndex())->GetChars();
		}

		const wchar_t* GetString() {

			if (!this)
				return _(L"");

			return GetGNames()->GetEntryByIndex(GetDisplayIndex())->GetWchars();
		}

		static FNamePool* GetGNames() {
			return GNames;
		}

		static void InitManually(FNamePool* Location)
		{
			GNames = Location;
		}

		bool operator==(const FName& Other) const
		{
			return ComparisonIndex == Other.ComparisonIndex && Number == Other.Number;
		}
		bool operator!=(const FName& Other) const
		{
			return ComparisonIndex != Other.ComparisonIndex || Number != Other.Number;
		}

	private:
		static inline FNamePool* GNames = nullptr;
 	};

}