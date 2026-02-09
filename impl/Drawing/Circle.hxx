#pragma once

#include <includes.h>

using namespace UI::Primitives;

namespace UI::Elements
{
	class Circle
	{
	public:
		Color<uint8_t> color;
		Vector2<float> position;
		float radius;
		bool clickable;

		Circle(ClickUI& ui, const Vector2<float>& _position, float _radius,
			const Color<uint8_t>& _color, bool _clickable)
			: position(_position), radius(_radius), color(_color), clickable(_clickable)
		{
			SDL_SetRenderDrawColor(ui.renderer, color.r, color.g, color.b, color.a);

			constexpr int MAX_SEGMENTS = 2048;
			int segments = std::min<int>(MAX_SEGMENTS, std::max<int>(16, (int)(radius * 2)));
			SDL_FPoint points[MAX_SEGMENTS + 1]{};

			for (int i = 0; i <= segments; i++)
			{
				float angle = (float)i * 2.0f * 3.14159265f / (float)segments;
				points[i] =
				{
					position.x + cos(angle) * radius,
					position.y + sin(angle) * radius
				};
				
			}

			SDL_RenderLines(ui.renderer, points, segments + 1);

			if (clickable)
			{
				SDL_FRect clickableRect = {
					position.x - radius,
					position.y - radius,
					radius * 2,
					radius * 2
				};

				ui.AddClickableRegion(clickableRect);
			}
		}
	};
}
