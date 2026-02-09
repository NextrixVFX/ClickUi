#pragma once

#include <includes.h>

using namespace UI::Primitives;

namespace UI::Elements
{
	class Divider : public Base
	{
	private:
		bool _ = false;

	public:
		std::string text;
		
		Divider(ClickUI* _ui, Vector2<float>& _position, const Vector2<float>& _size, std::string _text, const Color<uint8_t>& _color)
			: Base(_ui, _position, _size, _color, _), text(_text)
		{	
			
		}

		void Render()
		{
			if (!visible)
				return;

			Label dividerLabel(
				*ui, { position.x + width / 16.0f, position.y + (height / 2.0f) - 6.0f },
				text, ui->font_10, {80, 80, 80, 255}
			);

		}
	};
}