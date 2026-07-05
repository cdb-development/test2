#define powFFFFFFFFFFFFFFFFFFFFFF(n) (n)*(n)

#define M_PI 3.14159265358979323846f
#define M_RADPI	57.295779513082f
#define PI 3.14159265358979323846
#define PI_2 1.57079632679489661923
#define M_PI_F ((float)(M_PI))
#define RAD2DEG(x) ((float)(x) * (float)(180.f / M_PI_F))
#define DEG2RAD(x) ((float)(x) * (float)(M_PI_F / 180.f))

inline unsigned short lfsr = 0xACE1u;
inline unsigned int bit = 0;


inline unsigned int seed;

namespace Math
{
	inline float Epsilon = 1E-45f;
	inline float Increment(float f)
	{
		if (f == 0.f)
		{
			return (float)Epsilon;
		}
		int num = *(int*)(&f);
		num = ((f > 0.f) ? (num + 1) : (num - 1));
		return *(float*)(&num);
	}

	inline float Decrement(float f)
	{
		if (f == 0.f)
		{
			return -1E-45f;
		}
		int num = *(int*)(&f);
		num = ((f > 0.f) ? (num - 1) : (num + 1));
		return *(float*)(&num);
	}

	inline float m_Clamp(float value, float min, float max) {
		bool flag = value < min;
		if (flag)
		{
			value = min;
		}
		else
		{
			bool flag2 = value > max;
			if (flag2)
			{
				value = max;
			}
		}
		return value;
	}
	inline int i_Clamp(int value, int min, int max) {
		bool flag = value < min;
		if (flag)
		{
			value = min;
		}
		else
		{
			bool flag2 = value > max;
			if (flag2)
			{
				value = max;
			}
		}
		return value;
	}
	inline float pow(float base, int exponent) {
		float result = 1.0f;
		bool isNegative = (exponent < 0);

		if (isNegative) {
			exponent = -exponent;
		}

		for (int i = 0; i < exponent; ++i) {
			result *= base;
		}

		if (isNegative) {
			return 1.0f / result;
		}

		return result;
	}
	inline float acosf(float x) {
		if (x < -1.0f) return M_PI;
		if (x > 1.0f) return 0.0f;

		float result = 0.0f;
		float term = x;
		float numerator = 1.0f;
		float denominator = 1.0f;

		for (int n = 0; n < 10; n++) {
			result += term / denominator;

			numerator *= (2 * n + 1) * (2 * n + 2);
			denominator *= (n + 1) * (n + 1);
			term *= -x * x;
		}

		result = M_PI / 2 - result;

		return result;
	}

	inline float Lerp(float a, float b, float t)
	{
		return a + (b - a) * t;
	}

	inline unsigned my_rand()
	{
		if (!lfsr) {
			lfsr = 0xACE1u; bit = 0;
		}
		bit = ((lfsr >> 0) ^ (lfsr >> 2) ^ (lfsr >> 3) ^ (lfsr >> 5)) & 1;
		return lfsr = (lfsr >> 1) | (bit << 15);
	}

	inline int rand() {
		seed = (seed * 1103515245 + 12345) & 0xFFFFFFFF;
		return (seed >> 16) & 0x7FFF;
	}

	inline float NormalizeAngle(float angle) {
		while (angle > 360.0f) {
			angle -= 360.0f;
		}
		while (angle < 0.0f) {
			angle += 360.0f;
		}
		return angle;
	}

	inline float my_sqrt(float number) {
		long        i;
		float       x2, y;
		const float threehalfs = 1.5F;

		x2 = number * 0.5F;
		y = number;
		i = *(long*)&y; // floating point bit level hacking [sic]
		i = 0x5f3759df - (i >> 1); // Newton's approximation
		y = *(float*)&i;
		y = y * (threehalfs - (x2 * y * y)); // 1st iteration
		y = y * (threehalfs - (x2 * y * y)); // 2nd iteration

		return 1 / y;
	}

	inline float sqrtn1(const float& x)
	{
		union
		{
			int i;
			float x;
		} u;
		u.x = x;
		u.i = (1 << 29) + (u.i >> 1) - (1 << 22);

		u.x = u.x + x / u.x;
		u.x = 0.25f * u.x + x / u.x;

		return u.x;
	}

	inline float my_sin(float x)
	{
		// useful to pre-calculate
		double x2 = x * x;
		double x4 = x2 * x2;

		// Calculate the terms
		// As long as abs(x) < sqrt(6), which is 2.45, all terms will be positive.
		// Values outside this range should be reduced to [-pi/2, pi/2] anyway for
		// accuracy. Some care has to be given to the factorials. They can be
		// pre-calculated by the compiler, but the value for the higher ones will exceed
		// the storage capacity of int. so force the compiler to use unsigned long longs
		// (if available) or doubles.
		double t1 = x * (1.0 - x2 / (2 * 3));
		double x5 = x * x4;
		double t2 = x5 * (1.0 - x2 / (6 * 7)) / (1.0 * 2 * 3 * 4 * 5);
		double x9 = x5 * x4;
		double t3 = x9 * (1.0 - x2 / (10 * 11)) / (1.0 * 2 * 3 * 4 * 5 * 6 * 7 * 8 * 9);
		double x13 = x9 * x4;
		double t4 = x13 * (1.0 - x2 / (14 * 15)) /
			(1.0 * 2 * 3 * 4 * 5 * 6 * 7 * 8 * 9 * 10 * 11 * 12 * 13);
		double x14 = x13 * x4;
		double t5 =
			x14 * (1.0 - x2 / (18 * 19)) /
			(1.0 * 2 * 3 * 4 * 5 * 6 * 7 * 8 * 9 * 10 * 11 * 12 * 13 * 14 * 15 * 16 * 17);
		double x15 = x14 * x4;
		double t6 = x15 * (1.0 - x2 / (22 * 23)) /
			(1.0 * 2 * 3 * 4 * 5 * 6 * 7 * 8 * 9 * 10 * 11 * 12 * 13 * 14 * 15 *
				16 * 17 * 18 * 19 * 20 * 21);
		// add some more if your accuracy requires them.
		// But remember that x is smaller than 2, and the factorial grows very fast
		// so I doubt that 2^17 / 17! will add anything.
		// Even t4 might already be too small to matter when compared with t1.

		// Sum backwards
		double result = t6;
		result += t5;
		result += t4;
		result += t3;
		result += t2;
		result += t1;

		return result;
	}

	inline float my_cos(float x) { return my_sin(x + PI_2); }

	inline float my_fabsf(float x) {
		// Check the sign of x and return its absolute value
		return (x < 0.0f) ? -x : x;
	}

	inline float my_fmodf(float x, float y) {
		if (y == 0.0f) {
			// Handle division by zero, typically this would be undefined
			return NAN;  // Return NaN to indicate an error
		}

		// Compute the integer quotient
		int quotient = static_cast<int>(x / y);

		// Compute the remainder
		float remainder = x - quotient * y;

		// Adjust remainder to have the same sign as x
		if (x < 0.0f && remainder > 0.0f) {
			remainder -= my_fabsf(y);
		}
		else if (x > 0.0f && remainder < 0.0f) {
			remainder += my_fabsf(y);
		}

		return remainder;
	}

	const float EPSILON = 1e-6f;
	inline float my_tanf(float x) {
 		x = my_fmodf(x, static_cast<float>(M_PI));

 		float sin_x = my_sin(x);
		float cos_x = my_cos(x);

 		if (my_fabsf(cos_x) < EPSILON) {
 			return (sin_x > 0) ? INFINITY : -INFINITY;
		}

		return sin_x / cos_x;
	}

}



class Vector3
{
public:
	double x, y, z;

	Vector3() {
		x = y = z = 0.0f;
	}

	Vector3(double X, double Y, double Z) {
		x = X; y = Y; z = Z;
	}

	double operator[](int i) const {
		return ((double*)this)[i];
	}

	Vector3& operator-=(double v) {
		x -= v; y -= v; z -= v; return *this;
	}

	Vector3 operator*(double v) const {
		return Vector3(x * v, y * v, z * v);
	}

    Vector3 operator*(Vector3 v) const {
        return Vector3(x * v.x, y * v.y, z * v.z);
    }

	Vector3 operator/(double v) const
	{
		return Vector3(x / v, y / v, z / v);
	}

	Vector3& operator+=(const Vector3& v) {
		x += v.x; y += v.y; z += v.z; return *this;
	}

	Vector3 operator-(const Vector3& v) const {
		return Vector3(x - v.x, y - v.y, z - v.z);
	}
	bool operator==(const Vector3& b) const {
		return x == b.x && y == b.y && z == b.z;
	}
	Vector3& operator-=(const Vector3& v) {
		x -= v.x; y -= v.y; z -= v.z; return *this;
	}

	Vector3& operator/=(double input) {
		x /= input;
		y /= input;
		z /= input;
		return *this;
	}

	Vector3 operator+(const Vector3& v) const {
		return Vector3(x + v.x, y + v.y, z + v.z);
	}
	static inline Vector3 Zero() {
		return Vector3(0.0f, 0.0f, 0.0f);
	}
 
	inline double Magnitude()
	{
		return Math::my_sqrt((x * x) + (y * y) + (z * z));
	}
	inline bool Empty() { return x == 0 && y == 0 && z == 0; }
	inline Vector3 Normalized() {
		double len = Magnitude();
		return Vector3(x / len, y / len, z / len);
	}
 
	inline double Magnitude2D()
	{
		return Math::my_sqrt(this->x * this->x + this->z * this->z);
	}

	inline Vector3 Normalize()
	{
		Vector3 out = *this;
		auto l = Magnitude();
		if (l == 0)
			return *this;
		;
		out.x /= l;
		out.y /= l;
		out.z /= l;
		return out;
	}

	inline Vector3 midPoint(Vector3 v2)
	{
		return Vector3((x + v2.x) / 2, (y + v2.y) / 2, (z + v2.z) / 2);
	}

	inline double Distance3D(const Vector3& Src, const Vector3& Dst)
	{
		return Math::my_sqrt(powFFFFFFFFFFFFFFFFFFFFFF((Src.x - Dst.x), 2) + powFFFFFFFFFFFFFFFFFFFFFF((Src.y - Dst.y), 2) + powFFFFFFFFFFFFFFFFFFFFFF((Src.z - Dst.z), 2));
	}

	inline double Dot(const Vector3& Vec2) {
		return this->x * Vec2.x + this->y * Vec2.y + this->z * Vec2.z;
	}

	inline double Distance(const Vector3& vector)
	{
		return Math::my_sqrt(
			(x - vector.x) * (x - vector.x) +
			(y - vector.y) * (y - vector.y) +
			(z - vector.z) * (z - vector.z));
	}

	inline double Distance2D(Vector3 vector) const {
		auto direction = (*this - vector);
		return direction.Magnitude2D();
	}

	static inline Vector3 MoveTowards(Vector3 current, Vector3 target, double maxDistanceDelta)
	{
		double num = target.x - current.x;
		double num2 = target.y - current.y;
		double num3 = target.z - current.z;
		double num4 = num * num + num2 * num2 + num3 * num3;
		bool flag = num4 == 0.f || (maxDistanceDelta >= 0.f && num4 <= maxDistanceDelta * maxDistanceDelta);
		Vector3 result;
		if (flag)
		{
			result = target;
		}
		else
		{
			double num5 = (double)Math::my_sqrt((double)num4);
			result = Vector3(current.x + num / num5 * maxDistanceDelta, current.y + num2 / num5 * maxDistanceDelta, current.z + num3 / num5 * maxDistanceDelta);
		}
		return result;
	}

	inline Vector3 XZ3D()
	{
		return Vector3(this->x, 0.f, this->z);
	}
};

class Vector2 {
public:
	double x, y;

	Vector2() {
		x = y = 0.0f;
	}

	Vector2 operator*(double v) const {
		return Vector2(x * v, y * v);
	}

	Vector2 operator/(double v) const {
		return Vector2(x / v, y / v);
	}
	Vector2(double X, double Y) {
		x = X; y = Y;
	}

	Vector2 operator-(const Vector2& v) const {
		return Vector2(x - v.x, y - v.y);
	}

	Vector2 operator+(const Vector2& v) const {
		return Vector2(x + v.x, y + v.y);
	}

	Vector2& operator+=(const Vector2& v) {
		x += v.x; y += v.y; return *this;
	}

	inline bool empty() {
		return x == 0 && y == 0;
	}

	inline bool Zero() const {
		return (x > -0.1f && x < 0.1f && y > -0.1f && y < 0.1f);
	}

	static inline Vector2 Zero2() {
		return Vector2(0.0f, 0.0f);
	}

	inline double Length() {
		return Math::sqrtn1(x * x + y * y);
	}


	inline Vector2 Normalize() {
		return Vector2(this->x / Length(), this->y / Length());
	}

	inline void NormalizePredict()
	{

		if (x < -89)
			x = -89;

		else if (x > 89)
			x = 89;

		if (y < -360)
			y += 360;

		else if (y > 360)
			y -= 360;

	}

	inline double Distance(Vector2 b)
	{
		return Math::my_sqrt(powFFFFFFFFFFFFFFFFFFFFFF(b.x - x) + powFFFFFFFFFFFFFFFFFFFFFF(b.y - y));
	}

private:
	inline double sqrLength() {
		return (x * x + y * y);
	}

};


struct Matrix
{
	float m[4][4];

	Matrix() { ZeroMemory(this, sizeof(Matrix)); }
	Matrix(const Vector3& rotation, const Vector3& origin = { 0.0, 0.0, 0.0 })
	{
		float radPitch = rotation.x * PI / 180.f;
		float radYaw = rotation.y * PI / 180.f;
		float radRoll = rotation.z * PI / 180.f;

		float SP = Math::my_sin(radPitch);
		float CP = Math::my_cos(radPitch);
		float SY = Math::my_sin(radYaw);
		float CY = Math::my_cos(radYaw);
		float SR = Math::my_sin(radRoll);
		float CR = Math::my_cos(radRoll);

		m[0][0] = CP * CY;
		m[0][1] = CP * SY;
		m[0][2] = SP;
		m[0][3] = 0.f;
		m[1][0] = SR * SP * CY - CR * SY;
		m[1][1] = SR * SP * SY + CR * CY;
		m[1][2] = -SR * CP;
		m[1][3] = 0.f;
		m[2][0] = -(CR * SP * CY + SR * SY);
		m[2][1] = CY * SR - CR * SP * SY;
		m[2][2] = CR * CP;
		m[2][3] = 0.f;
		m[3][0] = origin.x;
		m[3][1] = origin.y;
		m[3][2] = origin.z;
		m[3][3] = 1.f;
	}

	Matrix operator*(const Matrix& m2) const
	{
		Matrix out;
		for (byte r = 0; r < 4; r++)
		{
			for (byte c = 0; c < 4; c++)
			{
				float sum = 0.f;

				for (byte i = 0; i < 4; i++)
					sum += m[r][i] * m2.m[i][c];

				out.m[r][c] = sum;
			}
		}

		return out;
	}
	__forceinline void operator*=(const Matrix& m2) { *this = this->operator*(m2); }
};