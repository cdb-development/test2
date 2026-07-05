#pragma once

namespace Render
{

	inline Vector2 ScreenSize = Vector2();
	inline Vector2 ScreenCenter = Vector2(ScreenSize.x / 2.0, ScreenSize.y / 2.0);

	inline void Line(UCanvas* Canvas, Vector2 a, Vector2 b, FLinearColor color, float thickness)
	{
		Canvas->K2_DrawLine(a, b, thickness, color);
	}

	inline void Text(UCanvas* Canvas, EngineUtils::FString content, Vector2 screen, FLinearColor color, bool center_x, bool center_y, bool outlined, double scale = 1.00, UFont* font = UFont::MediumFont)
	{
		Canvas->K2_DrawText(font, content, screen, Vector2(scale, scale), color, scale, center_x, center_y, outlined);
	}

	inline void DrawRectFilled(UCanvas* Canvas, Vector2 position, Vector2 size, FLinearColor render_color)
	{
		for (int i = 0; i < size.y; i++)
		{
			Render::Line(Canvas, Vector2(position.x, position.y + i), Vector2(position.x + size.x, position.y + i), render_color, 1.f);
		}
	}

	inline void RoundedRectFilled(UCanvas* Canvas, Vector2 PositionA, Vector2 PositionB, FLinearColor RenderColor, double Radius, double Segments)
	{
		double Step = M_PI * 2.0 / Segments;

		for (double deg = 0; deg < M_PI * 2; deg += Step)
		{
			double x1 = Radius * UKismetMathLibrary::Cos(deg) + PositionA.x;
			double y1 = Radius * UKismetMathLibrary::Sin(deg) + PositionA.y;
			double x2 = Radius * UKismetMathLibrary::Cos(deg + Step) + PositionA.x;
			double y2 = Radius * UKismetMathLibrary::Sin(deg + Step) + PositionA.y;

			Render::Line(Canvas, Vector2(x1, y1), Vector2(x2, y2), RenderColor, 1.f);
		}
	}

	inline void DrawRect(UCanvas* Canvas, Vector2 position, Vector2 size, FLinearColor render_color, float thickness)
	{
		Render::Line(Canvas, Vector2(position.x, position.y), Vector2(position.x + size.x, position.y), render_color, thickness);
		Render::Line(Canvas, Vector2(position.x + size.x, position.y), Vector2(position.x + size.x, position.y + size.y), render_color, thickness);
		Render::Line(Canvas, Vector2(position.x + size.x, position.y + size.y), Vector2(position.x, position.y + size.y), render_color, thickness);
		Render::Line(Canvas, Vector2(position.x, position.y + size.y), Vector2(position.x, position.y), render_color, thickness);
	}

	inline void Circle(UCanvas* Canvas, Vector2 position, FLinearColor color, double radius, double segments, bool filled)
	{
		double step = M_PI * 2.0 / segments;
		int count = 0;
		Vector2 vectors[128];

		for (double deg = 0; deg < M_PI * 2; deg += step)
		{
			double x_1 = radius * UKismetMathLibrary::Cos(deg) + position.x;
			double y_1 = radius * UKismetMathLibrary::Sin(deg) + position.y;
			double x_2 = radius * UKismetMathLibrary::Cos(deg + step) + position.x;
			double y_2 = radius * UKismetMathLibrary::Sin(deg + step) + position.y;

			vectors[count].x = x_1;
			vectors[count].y = y_1;
			vectors[count + 1].x = x_2;
			vectors[count + 1].y = y_2;

			if (filled)
			{
				for (double X = x_1; X <= x_2; X += 1.0)
				{
					double Y = position.y + radius * UKismetMathLibrary::Sin(UKismetMathLibrary::Acos((X - position.x) / radius));
					Render::Line(Canvas, Vector2(X, y_1), Vector2(X, Y), color, 1.0f);
					Render::Line(Canvas, Vector2(X, Y), Vector2(X, y_2), color, 1.0f);
				}
			}
			else
			{
				Render::Line(Canvas, Vector2(vectors[count].x, vectors[count].y), Vector2(x_2, y_2), color, 1.0f);
			}
		}
	}
}

namespace Wrapper
{
	struct DrawListMember
	{
		int DrawType;

		EngineUtils::FString Content;

		Vector2 PositionA, PositionB;
		FLinearColor Color;

		float Thickness;

		double Radius;
		double Segments;
		bool Filled;

		bool Outlined;
		bool Centered;

		double TextSize;

		bool Rounded;
	};

	inline int LastForegroundIndex = 0;
	inline DrawListMember ForegroundDrawList[9999];

	inline int LastDefaultIndex = 0;
	inline DrawListMember DefaultDrawList[9999];

	inline void ClearTargets()
	{
		LastDefaultIndex = 0;
		LastForegroundIndex = 0;
	}

	inline void Render(UCanvas* Canvas)
	{
		for (int i = 0; i < LastDefaultIndex; i++)
		{
			DrawListMember Member = DefaultDrawList[i];

			if (Member.DrawType == 1)
			{
				Render::Line(Canvas, Member.PositionA, Member.PositionB, Member.Color, Member.Thickness);
			}
			else if (Member.DrawType == 2)
			{
				Render::DrawRect(Canvas, Member.PositionA, Member.PositionB, Member.Color, Member.Thickness);
			}
			else if (Member.DrawType == 3)
			{
				Render::DrawRectFilled(Canvas, Member.PositionA, Member.PositionB, Member.Color);
			}
			else if (Member.DrawType == 4)
			{
				Render::Text(Canvas, Member.Content, Member.PositionA, Member.Color, Member.Centered, false, Member.Outlined, Member.TextSize);
			}
			else if (Member.DrawType == 5)
			{
				Render::Circle(Canvas, Member.PositionA, Member.Color, Member.Radius, Member.Segments, Member.Filled);
			}
		}

		for (int i = 0; i < LastForegroundIndex; i++)
		{
			DrawListMember Member = ForegroundDrawList[i];

			if (Member.DrawType == 1)
			{
				Render::Line(Canvas, Member.PositionA, Member.PositionB, Member.Color, Member.Thickness);
			}
			else if (Member.DrawType == 2)
			{
				Render::DrawRect(Canvas, Member.PositionA, Member.PositionB, Member.Color, Member.Thickness);
			}
			else if (Member.DrawType == 3)
			{
				Render::DrawRectFilled(Canvas, Member.PositionA, Member.PositionB, Member.Color);
			}
			else if (Member.DrawType == 4)
			{
				Render::Text(Canvas, Member.Content, Member.PositionA, Member.Color, Member.Centered, false, Member.Outlined, Member.TextSize);
			}
			else if (Member.DrawType == 5)
			{
				Render::Circle(Canvas, Member.PositionA, Member.Color, Member.Radius, Member.Segments, Member.Filled);
			}
		}
	}

	inline void Line(Vector2 PositionA, Vector2 PositionB, FLinearColor RenderColor, float Thickness, bool ForceForeground = false)
	{

		if (LastForegroundIndex >= 9998 || LastDefaultIndex >= 9998)
			return;

		DrawListMember Member;

		Member.DrawType = 1;
		Member.PositionA = PositionA;
		Member.PositionB = PositionB;
		Member.Color = RenderColor;
		Member.Thickness = Thickness;

		if (ForceForeground)
		{
			ForegroundDrawList[LastForegroundIndex] = Member;
			LastForegroundIndex += 1;
		}
		else
		{
			DefaultDrawList[LastDefaultIndex] = Member;
			LastDefaultIndex += 1;
		}
	}

	inline void Rect(Vector2 PositionA, Vector2 PositionB, FLinearColor RenderColor, float Thickness, bool ForceForeground = false)
	{
		if (LastForegroundIndex >= 9998 || LastDefaultIndex >= 9998)
			return;

		DrawListMember Member;

		Member.DrawType = 2;
		Member.PositionA = PositionA;
		Member.PositionB = PositionB;
		Member.Color = RenderColor;
		Member.Thickness = Thickness;

		if (ForceForeground)
		{
			ForegroundDrawList[LastForegroundIndex] = Member;
			LastForegroundIndex += 1;
		}
		else
		{
			DefaultDrawList[LastDefaultIndex] = Member;
			LastDefaultIndex += 1;
		}
	}

	inline void RectFilled(Vector2 PositionA, Vector2 PositionB, FLinearColor RenderColor, bool ForceForeground = false)
	{

		if (LastForegroundIndex >= 9998 || LastDefaultIndex >= 9998)
			return;

		DrawListMember Member;

		Member.DrawType = 3;
		Member.PositionA = PositionA;
		Member.PositionB = PositionB;
		Member.Color = RenderColor;

		if (ForceForeground)
		{
			ForegroundDrawList[LastForegroundIndex] = Member;
			LastForegroundIndex += 1;
		}
		else
		{
			DefaultDrawList[LastDefaultIndex] = Member;
			LastDefaultIndex += 1;
		}
	}

	inline void Text(EngineUtils::FString Content, Vector2 Position, FLinearColor RenderColor, bool Centered = false, bool Outlined = false, bool ForceForeground = false, double TextSize = 1.0)
	{
		if (LastForegroundIndex >= 9998 || LastDefaultIndex >= 9998)
			return;

		DrawListMember Member;

		Member.DrawType = 4;
		Member.Content = EngineUtils::FString(Content.c_str(), Content.Size());
		Member.PositionA = Position;
		Member.Color = RenderColor;
		Member.Centered = Centered;
		Member.Outlined = Outlined;
		Member.TextSize = TextSize;

		if (ForceForeground)
		{
			ForegroundDrawList[LastForegroundIndex] = Member;
			LastForegroundIndex += 1;
		}
		else
		{
			DefaultDrawList[LastDefaultIndex] = Member;
			LastDefaultIndex += 1;
		}
	}

	inline void Circle(Vector2 Position, FLinearColor RenderColor, double Radius, double Segments, bool Filled = false, bool ForceForeground = false)
	{
		if (LastForegroundIndex >= 9998 || LastDefaultIndex >= 9998)
			return;

		DrawListMember Member;

		Member.DrawType = 5;
		Member.PositionA = Position;
		Member.Color = RenderColor;
		Member.Radius = Radius;
		Member.Segments = Segments;
		Member.Filled = Filled;

		if (ForceForeground)
		{
			ForegroundDrawList[LastForegroundIndex] = Member;
			LastForegroundIndex += 1;
		}
		else
		{
			DefaultDrawList[LastDefaultIndex] = Member;
			LastDefaultIndex += 1;
		}
	}
}

class GUI
{
public:

	inline void Initialize()
	{
		this->BackgroundColor = FLinearColor(0.01f, 0.01f, 0.01f, 1.f);
		this->MainColor = FLinearColor(1.f, 0.1f, 0.1f, 1.f);
		this->FrameColor = FLinearColor(0.03f, 0.02f, 0.02f, 1.f);
		this->FrameHoveredColor = FLinearColor(0.04f, 0.02f, 0.02f, 1.f);
		this->FramePressedColor = FLinearColor(0.05f, 0.02f, 0.02f, 1.f);
		this->TextColor = FLinearColor(1.f, 1.f, 1.f, 1.f);

		this->Position = Vector2(200, 200);
		this->Size = Vector2(800, 600);
	}

	inline Vector2 MenuPos() {
		return this->Position;
	}

	inline bool CheckHovered(Vector2 pos, Vector2 Size)
	{
		if (this->Cursor.x > pos.x && this->Cursor.y > pos.y)
			if (this->Cursor.x < pos.x + Size.x && this->Cursor.y < pos.y + Size.y)
				return true;

		return false;
	}

	inline void Combobox(EngineUtils::FString Content, int* Value, bool* Active, EngineUtils::FString* Arguments, int NumArguments)
	{
 
		this->Offset.y += 5;

		Vector2 Current = this->Position + this->Offset;
		Vector2 Size = Vector2(80, 18);

		bool Hovered = this->CheckHovered(Current, Size);
		bool Clicked = this->LeftMouseClicked && Hovered;
		bool AnyHovered = Hovered;

		if (Clicked)
		{
			if (*Active)
				*Active = false;
			else if (!this->TotalOpenPopups)
				*Active = true;
		}

		Wrapper::RectFilled(Current, Size, this->FrameColor);
		Wrapper::Rect(Current, Size, FLinearColor(0.f, 0.f, 0.f, 1.f), 1.f);

		Wrapper::Text(Arguments[*Value], Vector2(Current.x + (Size.x / 2) - 2, Current.y + 3), this->TextColor, true, false, true, 0.8);
		Wrapper::Text(Content, Vector2(Current.x + Size.x + 10, Current.y + 1), this->TextColor, false, false);

		if (*Active)
		{
			this->TotalOpenPopups += 1;

			Current.x += 6;
			Size.x -= 6 * 2;

			Vector2 SelectionStart = Vector2(Current.x, Current.y + Size.y);

			for (int i = 0; i < NumArguments; i++)
			{
				Current.y += Size.y;

				bool ItemHovered = this->CheckHovered(Current, Size);
				bool ItemClicked = ItemHovered && this->LeftMouseClicked;
				FLinearColor ItemColor = this->FrameColor;

				if (ItemHovered && !AnyHovered)
					AnyHovered = true;

				if (ItemClicked)
					*Value = i;

				if (ItemHovered)
					ItemColor = this->FrameHoveredColor;
				else if (*Value == i)
					ItemColor = this->FramePressedColor;

				Wrapper::RectFilled(Current, Size, ItemColor, true);

				Wrapper::Text(Arguments[i], Vector2(Current.x + (Size.x / 2), Current.y + 2), this->TextColor, true, false, true, 0.8);
			}

			Wrapper::Rect(SelectionStart, Size, FLinearColor(0.f, 0.f, 0.f, 1.f), 1.f, true);
		}

		bool ClickedSomewhereElse = !AnyHovered && this->LeftMouseClicked;

		if (ClickedSomewhereElse && *Active)
			*Active = false;

		this->Offset.y += 24; // 28
	}

	inline void Checkbox(EngineUtils::FString Content, bool* Option)
	{
		this->Offset.y += 6;

		Vector2 Current = this->Position + this->Offset;
		Vector2 Size = Vector2(8, 8);
		FLinearColor RenderColor;

		bool Hovered = this->CheckHovered(Vector2(Current.x - 1, Current.y - 1), Vector2(Size.x + 100, Size.y + 1));
		bool Clicked = this->LeftMouseClicked && Hovered;

		if (*Option)
			RenderColor = this->MainColor;
		else if (Hovered)
			RenderColor = this->FrameHoveredColor;
		else
			RenderColor = this->FrameColor;

		if (Clicked && !this->TotalOpenPopups) *Option = !*Option;

		Wrapper::RectFilled(Current, Size, RenderColor);
		Wrapper::Rect(Current, Size, FLinearColor(0.f, 0.f, 0.f, 1.f), 1.f);

		Wrapper::Text(Content, Vector2(Current.x + Size.x + 3, Current.y - 5), this->TextColor, false, false);

		this->Offset.y += 13;
	}

	inline void Slider(EngineUtils::FString Content, double* Value, double Min, double Max)
	{
		this->Offset.y += 6;

		Vector2 Current = this->Position + this->Offset;
		Vector2 Size = Vector2(90, 9);
		FLinearColor RenderColor;

		bool Hovered = this->CheckHovered(Current, Size);
		bool Down = this->LeftMouseDown && Hovered;

		if (Hovered && Down && !this->TotalOpenPopups)
		{
			*Value = ((this->Cursor.x - Current.x) * ((Max - Min) / Size.x)) + Min;
			if (*Value < Min) *Value = Min;
			if (*Value > Max) *Value = Max;
		}

		if (Down)
			RenderColor = this->FramePressedColor;
		else if (Hovered)
			RenderColor = this->FrameHoveredColor;
		else
			RenderColor = this->FrameColor;

		Wrapper::RectFilled(Vector2(Current.x, Current.y + 1), Vector2(Size.x, Size.y - 2), RenderColor);
		Wrapper::Rect(Vector2(Current.x, Current.y + 1), Vector2(Size.x, Size.y - 2), FLinearColor(0.f, 0.f, 0.f, 1.f), 1.f);

		double Percent = Size.x / (Max - Min);
		Vector2 Point = Vector2(Percent * (*Value - Min), Size.y);
		Wrapper::RectFilled(Vector2(Current.x + Point.x - 2, Current.y - 3), Vector2(4, Size.y + 4), this->MainColor); // Current.x + Point.x + 2

		EngineUtils::FString ConvertedContent = UKismetStringLibrary::BuildString_Int(Content, EngineUtils::FString(_(L": ")), int(*Value), EngineUtils::FString(_(L" ")));
		Wrapper::Text(ConvertedContent, Vector2(Current.x + Size.x + 3, Current.y - 5), this->TextColor, false, false, false);

		this->Offset.y += 14;
	}

	inline bool MenuButton(EngineUtils::FString Content, bool Active)
	{
		Vector2 Current = this->Position + this->Offset;
		Vector2 Size = Vector2(100, 35);
		FLinearColor RenderColor;

		bool Hovered = this->CheckHovered(Current, Size);
		bool Clicked = this->LeftMouseClicked && Hovered;

		if (Active)
			RenderColor = this->MainColor;
		else if (Hovered)
			RenderColor = this->FrameHoveredColor;
		else
			RenderColor = this->FrameColor;

		Wrapper::RectFilled(Current, Vector2(4, Size.y), RenderColor);
		Wrapper::Rect(Current, Vector2(4, Size.y), FLinearColor(0.f, 0.f, 0.f, 1.f), 1.f);

		Wrapper::Text(Content, Vector2(Current.x + 9, Current.y + 10), this->TextColor, false, false);

		this->Offset.y += 44;

		return Clicked && !this->TotalOpenPopups;
	}

	inline bool Button(EngineUtils::FString Text)
	{
		this->Offset.y += 5;

		Vector2 Current = this->Position + this->Offset;
		Vector2 Size = Vector2(80.0, 20.0);
		FLinearColor RenderColor;

		bool Hovered = this->CheckHovered(Current, Size);
		bool Clicked = this->LeftMouseClicked && Hovered;
		bool Down = this->LeftMouseDown && Hovered;

		if (Down)
			RenderColor = this->FramePressedColor;
		else if (Hovered)
			RenderColor = this->FrameHoveredColor;
		else
			RenderColor = this->FrameColor;

		Wrapper::RectFilled(Current, Size, RenderColor);
		Wrapper::Rect(Current, Size, FLinearColor(0.f, 0.f, 0.f, 1.f), 1.f);

		Wrapper::Text(Text, Vector2(Current.x + (Size.x / 2) - 2, Current.y + 3), this->TextColor, true, false);

		this->Offset.y += 28;

		return Clicked && !this->TotalOpenPopups;
	}

	inline void Text(EngineUtils::FString Content)
	{
		Vector2 Current = this->Position + this->Offset;

		Wrapper::Text(Content, Current, this->TextColor, false, false);

		this->Offset.y += 16;
	}

	inline void TextColored(EngineUtils::FString Content, FLinearColor Color)
	{
		Vector2 Current = this->Position + this->Offset;

		Wrapper::Text(Content, Current, Color, false, false);

		this->Offset.y += 16;
	}

	inline Vector2 GetCurrent()
	{
		return this->Position + this->Offset;
	}

	inline void Space(double X, double Y)
	{
		this->Offset += Vector2(X, Y);
	}

	inline void PushX(double value)
	{
		this->Offset.x = value;
	}

	inline void PushY(double value)
	{
		this->Offset.y = value;
	}

	inline void AddOffset(Vector2 ToAddOffset)
	{
		this->Offset.x += ToAddOffset.x;
		this->Offset.y += ToAddOffset.y;
	}

	Vector2 StaticCursor;
	Vector2 StaticCalculated;
	inline bool CreateMenu(EngineUtils::FString title, APlayerController* PlayerController)
	{
		if (!this->AlreadyInitialized)
		{
			this->Initialize();

			this->AlreadyInitialized = true;
		}

		this->TotalOpenPopups = 0;
		this->Offset = Vector2(0, 0);

		this->Cursor = PlayerController->GetMousePosition();
		this->LeftMouseClicked = _GetAsyncKeyState(VK_LBUTTON) & 1;
		this->LeftMouseDown = _GetAsyncKeyState(VK_LBUTTON) & 0x8000;
		this->RightMouseClicked = _GetAsyncKeyState(VK_RBUTTON) & 1;
		this->RightMouseDown = _GetAsyncKeyState(VK_RBUTTON) & 0x8000;

		if (this->CheckHovered(this->Position, Vector2(this->Size.x, 30)) && LeftMouseDown)
		{
			if (StaticCursor.empty())
			{
				StaticCursor = this->Cursor;
			}

			if (StaticCalculated.empty())
			{
				StaticCalculated = StaticCursor - this->Position;
			}
		}

		if (!StaticCursor.empty() && !StaticCalculated.empty())
		{
			this->Position = this->Cursor - StaticCalculated;
		}

		if (!this->LeftMouseDown)
		{
			StaticCursor = Vector2();
			StaticCalculated = Vector2();
		}

 		Wrapper::RectFilled(this->Position, this->Size, this->BackgroundColor);
		Wrapper::RectFilled(this->Position, Vector2(this->Size.x, 30), FLinearColor(0.f, 0.f, 0.f, 1.f));
		Wrapper::Rect(this->Position, this->Size, FLinearColor(0.f, 0.f, 0.f, 1.f), 1.f);
		Wrapper::Text(title, this->Position + Vector2((this->Size.x / 2.0) - 5, 7), FLinearColor(1.f, 0.f, 0.f, 1.f), true, true);
		return true;
	}

	inline bool RenderMouse()
	{
		Wrapper::RectFilled(Vector2(this->Cursor.x - 4, this->Cursor.y - 4), Vector2(4, 4), this->TextColor, true);
		return true;
	}
private:
	bool AlreadyInitialized, LeftMouseClicked, RightMouseClicked, LeftMouseDown, RightMouseDown;
	Vector2 Position, Size, Offset, Cursor, ScreenCenter;
	FLinearColor BackgroundColor, MainColor, FrameColor, FrameHoveredColor, FramePressedColor, TextColor;
	int TotalOpenPopups;
};