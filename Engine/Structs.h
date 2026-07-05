#pragma once


struct FLinearColor
{
	FLinearColor() : r(0.f), g(0.f), b(0.f), a(0.f) {}
	FLinearColor(float r, float g, float b, float a) : r(r), g(g), b(b), a(a) {}

	operator bool() { return bool(this->r || this->g || this->b || this->a); }
	friend bool operator	== (const FLinearColor& a, const FLinearColor& b) { return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a; }

	float r, g, b, a;

	FLinearColor RGBTOLINEAR() {
		return FLinearColor(r / 255.f, g / 255.f, b / 255.f, a / 255.f);
	}

};

struct FKey
{
	EngineUtils::FName KeyName;
	char Details[0x14]; // Pad_28B4
};

struct FPlane : public Vector3
{
	FPlane() : W() { }
	FPlane(double W) : W(W) { }

	double W;
};

struct FMatrix
{
	FMatrix() : XPlane(), YPlane(), ZPlane(), WPlane() { }
	FMatrix(FPlane XPlane, FPlane YPlane, FPlane ZPlane, FPlane WPlane) : XPlane(XPlane), YPlane(YPlane), ZPlane(ZPlane), WPlane(WPlane) { }

	FPlane XPlane, YPlane, ZPlane, WPlane;
};

enum class EPalletState : char
{
	Up = 0,
	Falling = 1,
	Fallen = 2,
	Destroyed = 3,
	EPalletState_MAX = 4,
};

enum class EPlayerRole : char
{
	VE_None = 0,
	VE_Slasher = 1,
	VE_Camper = 2,
	VE_Observer = 3,
	Max = 4,
	EPlayerRole_MAX = 5,
};