#pragma once

namespace UI::Primitives
{
	template <typename T>
	class Vector2
	{
	public:
		T x, y;
		
		Vector2() : x(0), y(0) {}
		Vector2(float _x, float _y) : x(_x), y(_y) {}
		~Vector2() = default;

		[[nodiscard]] Vector2<T> operator+(const Vector2<T>& v) const noexcept
		{
			return Vector2<T>(x + v.x, y + v.y);
		}

		[[nodiscard]] Vector2<T> operator-(const Vector2<T>& v) const noexcept
		{
			return Vector2<T>(x - v.x, y - v.y);
		}

		[[nodiscard]] Vector2<T> operator*(const Vector2<T>& v) const noexcept
		{
			return Vector2<T>(x * v.x, y * v.y);
		}

		[[nodiscard]] Vector2<T> operator/(const Vector2<T>& v) const noexcept
		{
			return Vector2<T>(x / v.x, y / v.y);
		}
	};

	template <typename T>
	class Color
	{
	public:
		T r, g, b, a;
		Color() : r(0), g(0), b(0), a(255) {}
		Color(T _r, T _g, T _b, T _a = 255) : r(_r), g(_g), b(_b), a(_a) {}
		~Color() = default;

		Color<T> &operator=(const Color<T>& c) noexcept
		{
			r = c.r;
			g = c.g;
			b = c.b;
			a = c.a;
			return *this;
		}

		[[nodiscard]] Color<T> operator+(const Color<T>& c) const noexcept
		{
			return Color<T>(r + c.r, g + c.g, b + c.b, a + c.a);
		}
		[[nodiscard]] Color<T> operator-(const Color<T>& c) const noexcept
		{
			return Color<T>(r - c.r, g - c.g, b - c.b, a - c.a);
		}
		[[nodiscard]] Color<T> operator*(const Color<T>& c) const noexcept
		{
			return Color<T>(r * c.r, g * c.g, b * c.b, a * c.a);
		}
		[[nodiscard]] Color<T> operator/(const Color<T>& c) const noexcept
		{
			return Color<T>(r / c.r, g / c.g, b / c.b, a / c.a);
		}

		[[nodiscard]] Color<float> normalize() const noexcept
		{
			return Color<float>(
				r / 255.0f,
				g / 255.0f,
				b / 255.0f,
				a / 255.0f
			);
		}
	};

	enum class FontSize
	{
		Size12,
		Size14,
		Size18,
		Size24,
		Size30,
		Size36,
		Size48,
		Size72
	};
}

