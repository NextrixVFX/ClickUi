#pragma once

#include <includes.h>

using namespace UI::Primitives;

namespace UI::Elements
{
	class Line
	{
	public:
		Color<uint8_t> color;
		Vector2<float> start;
		Vector2<float> end;

		Line(ClickUI& ui, const Vector2<float>& _start, const Vector2<float>& _end, const Color<uint8_t>& _color)
			: start(_start), end(_end), color(_color)
		{
			SDL_SetRenderDrawColor(ui.renderer, color.r, color.g, color.b, color.a);
			SDL_RenderLine(ui.renderer, start.x, start.y, end.x, end.y);
		}
	};
}
