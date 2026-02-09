#pragma once

#include <includes.h>

using namespace UI::Primitives;

namespace UI::Elements
{
    class Base
    {
    private:
		inline static std::vector<Base*> allElements;
        bool wasMouseDown = false;

    public:
        ClickUI* ui;
        Color<uint8_t> color;
        Vector2<float>& position;
        float width, height;
        bool visible = true;
        bool hovered = false;
        bool& toggled;
		int zIndex;

        std::function<void(bool toggled)> onClick;

        Base(ClickUI* _ui, Vector2<float>& _position, const Vector2<float>& _size,
            const Color<uint8_t>& _color, bool& _toggled, std::function<void(bool toggled)> _onClick = {}, int _zIndex = 1)
            : ui(_ui),
            position(_position),
            width(_size.x),
            height(_size.y),
            color(_color),
            toggled(_toggled),
            onClick(_onClick),
            zIndex(_zIndex)
        {
			allElements.push_back(this);
        }

        virtual ~Base() = default;

        Base* getHighestZIndexElementAtPosition(float x, float y)
        {
            Base* highestElement = nullptr;
            int highestZIndex = INT_MIN;
            for (Base* element : allElements)
            {
                if (element->visible &&
                    x >= element->position.x && x <= element->position.x + element->width &&
                    y >= element->position.y && y <= element->position.y + element->height)
                {
                    if (element->zIndex > highestZIndex)
                    {
                        highestZIndex = element->zIndex;
                        highestElement = element;
                    }
                }
            }
            return highestElement;
		}

        void HandleMouse()
        {
            ClickUI _ui = *ui;

            bool mouseDown = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
            bool isOverElement =
                (_ui.mouseX >= position.x && _ui.mouseX <= position.x + width &&
                    _ui.mouseY >= position.y && _ui.mouseY <= position.y + height);
			Base* topElement = getHighestZIndexElementAtPosition(_ui.mouseX, _ui.mouseY);

			bool isTopElement = (topElement == this);
            hovered = isOverElement;

            // Simple click on release while over element
            if (!mouseDown && wasMouseDown && isOverElement && isTopElement)
            {
                toggled = !toggled;
                if (onClick) onClick(toggled);
            }

            wasMouseDown = mouseDown;
        }

        virtual void Render() = 0;
    };
}
