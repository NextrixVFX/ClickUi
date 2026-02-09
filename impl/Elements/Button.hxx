#pragma once

#include <includes.h>
#include <impl/Elements/Base.hxx>
#include <functional>

using namespace UI::Primitives;

namespace UI::Elements
{
    class Button : public Base
    {
    private:
        std::unique_ptr<Image> dotsIcon;
        double dotsAngle = 0.0;
        Vector2<float> tempPos = { 0.0f, 0.0f };

    public:
        std::string text;
		bool isOpened = false;
        float parentRadius;

        Button(ClickUI* _ui, Vector2<float>& _position, const Vector2<float>& _size, std::string _text, const Color<uint8_t>& _color,
                bool& _toggled, std::function<void(bool)> _onClick = nullptr, const float _parentRadius = 0.0f)
			: Base(_ui, _position, _size, _color, _toggled, _onClick), text(_text), parentRadius(_parentRadius)
        {
            
            dotsIcon = std::make_unique<Image>(
                ui, tempPos, Vector2<float>{ 24.0f, 24.0f },
                "DotsVertical.bmp", isOpened, dotsAngle, Color<uint8_t>{ 200, 200, 200, 255 },
                [&](bool _toggled) {
                    std::cout << "Opened Menu:\t" << _toggled << "\n";
                }, 1
            );
        }

        void Render() override
        {
            if (!visible)
                return;

            HandleMouse();

            Color<uint8_t> toggledColor = Color<uint8_t>(85, 57, 204, 255);
            Color<uint8_t> hoveredColor = Color<uint8_t>(2, 2, 2, 0);
            Color<uint8_t> baseColor = color;

            if (toggled)
            {
                baseColor = 
                    (hovered)
                    ? toggledColor + hoveredColor
                    : toggledColor;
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
				{ width, height }, 0.0f,
                baseColor, parentRadius
            );
            
            Color<uint8_t> labelColor = (toggled) ? Color<uint8_t>{ 220, 220, 220, 255 } : Color<uint8_t>{ 180, 180, 180, 255 };

            Label buttonLabel(
                *ui, { position.x + width / 8.0f, (position.y + height * 0.5f) - 6.0f },
                text, ui->font_12, labelColor
            );

            dotsIcon->position.x = position.x + width - (width / 10.0f);
            dotsIcon->position.y = (position.y + height * 0.5f) - 12.0f;
            dotsIcon->Render();
        }
    };
}