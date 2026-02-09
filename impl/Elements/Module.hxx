#pragma once

#include <includes.h>
#include <impl/Elements/Button.hxx>

using namespace UI::Primitives;

namespace UI::Elements
{
	class Module : public Button
	{
	public:
		
		Module(ClickUI* _ui, Vector2<float>& _position, const Vector2<float>& _size, std::string _text, const Color<uint8_t>& _color, 
			bool& _toggled, std::function<void(bool)> _onClick, const float _parentRadius = 0.0f)
			: Button(_ui, _position, _size, _text, _color, _toggled, _onClick, _parentRadius)
		{ 

		}

		~Module() = default;

		void Render() override
		{
			if (!visible)
				return;

			HandleMouse();

			Color<uint8_t> toggledColor = Color<uint8_t>(5, 5, 5, 0);
			Color<uint8_t> hoveredColor = Color<uint8_t>(2, 2, 2, 0);
			Color<uint8_t> baseColor = color;

			if (toggled)
			{
				baseColor =
					(hovered)
					? color + toggledColor + hoveredColor
					: color + toggledColor;
			}
			else if (hovered)
			{
				baseColor = color + hoveredColor;
			}
			else
			{
				baseColor = color;
			}

			RoundedRect background(
				*ui, position,
				{ width, height }, 1.0f,
				baseColor, parentRadius
			);

			Label buttonLabel(
				*ui, { position.x + width / 8.0f, (position.y + height * 0.5f) - 6.0f },
				text, ui->font_12, {180, 180, 180, 255}
			);

			Vector2<float> arrowPos = { position.x + width - width / 10.0f, (position.y + height * 0.5f) - 8.0f};
			
			double arrowAngle = (toggled) ? 90.0 : 180.0;

			Image arrowIcon(
				ui, arrowPos,
				{ 16, 16 }, "ArrowThin.bmp", toggled,
				arrowAngle, {200, 200, 200, 255}
			);

			arrowIcon.Render();
		}
	};
}