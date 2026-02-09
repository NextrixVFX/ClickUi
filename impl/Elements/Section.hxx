#pragma once

#include <includes.h>
#include <memory>

using namespace UI::Primitives;

namespace UI::Elements
{
	class Section : public Base
	{
	private:
		bool _ = false;
		bool isPinned = false;
		bool isMinimized = false;
		double minimizedAngle = 180.0;
		double pinAngle = 0.0;
		float sectionRadius = 5.0f;

		static Section* draggedSection;
		static Vector2<float> dragOffset;
		Vector2<float> tempPos = { 0, 0 };

		inline void HandleDragging(ClickUI& ui)
		{
			bool mouseDown = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
			bool isOverTitleBar = (ui.mouseX >= position.x && ui.mouseX <= position.x + width &&
				ui.mouseY >= position.y && ui.mouseY <= position.y + 50.0f);

			if (mouseDown && isOverTitleBar && draggedSection == nullptr)
			{
				draggedSection = this;
				dragOffset.x = std::max<float>(0.0f, ui.mouseX - position.x);
				dragOffset.y = std::max<float>(0.0f, ui.mouseY - position.y);
			}

			if (draggedSection == this && mouseDown)
			{
				position.x = std::max<float>(0.0f, ui.mouseX - dragOffset.x);
				position.y = std::max<float>(0.0f, ui.mouseY - dragOffset.y);
			}

			position.x = std::min<float>(ui.windowWidth - width, position.x);
			position.y = std::min<float>(ui.windowHeight - height, position.y);

			if (!mouseDown && draggedSection == this)
			{
				draggedSection = nullptr;
			}
		}

		inline float CalculateHeight() const
		{
			constexpr float TITLE_HEIGHT = 50.0f;
			constexpr float PADDING = 2.0f;

			float totalHeight = 0.0f;
			for (const auto& item : items)
			{
				if (!item->visible || isMinimized)
					continue;

				totalHeight += item->height;
			}

			return TITLE_HEIGHT + totalHeight + PADDING;
		}
		
		inline void RenderModifiers()
		{
			constexpr float MODULE_SPACING = 12.0f;
			constexpr float TITLE_HEIGHT = 50.0f;

			float currentX = position.x + width - (width / 10.0f);

			for (auto& modifier : modifiers)
			{
				if (!modifier->visible)
					continue;

				modifier->position.x = currentX;
				modifier->position.y = (position.y + TITLE_HEIGHT * 0.5f) - 8.0f;
				modifier->Render();

				currentX -= modifier->width + MODULE_SPACING;
			}
		}

		inline void RenderItems()
		{
			constexpr float MODULE_SPACING = 0.0f;
			constexpr float TITLE_HEIGHT = 50.0f;
			constexpr float PADDING_X = 2.0f;

			float currentY = position.y + TITLE_HEIGHT;

			for (auto& item : items)
			{
				if (!item->visible)
					continue;

				item->position.x = position.x + PADDING_X;
				item->position.y = currentY;
				item->Render();

				currentY += item->height + MODULE_SPACING;
			}
		}

	public:
		std::string title;

		std::vector<std::unique_ptr<Image>> modifiers;
		std::vector<std::unique_ptr<Base>> items;
		

		Section(ClickUI* _ui, std::string _title, Vector2<float>& _position,
			const Vector2<float>& _size, const Color<uint8_t>& _color)
			: Base(_ui, _position, _size, _color, _), title(_title)
		{
			height = CalculateHeight();
		}

		inline void AddModifiers(const bool& isMinimizable, const bool& isPinnable, const bool& isMainSection = false)
		{
			if (isMinimizable)
			{
				auto MinimizeButton = std::make_unique<Image>(
					ui, tempPos,
					Vector2<float>{ 16.0f, 16.0f }, "ArrowThin.bmp",
					isMinimized, minimizedAngle, Color<uint8_t>{ 200, 200, 200, 255 },
					[&](bool toggled)
					{
						minimizedAngle = (toggled) ? 90.0 : 180.0;
					}
				);

				modifiers.push_back(std::move(MinimizeButton));
			}

			if (isPinnable)
			{
				auto PinButton = std::make_unique<Image>(
					ui, tempPos,
					Vector2<float>{ 16.0f, 16.0f }, "Pin.bmp",
					isPinned, pinAngle, Color<uint8_t>{ 200, 200, 200, 255 }
				);

				modifiers.push_back(std::move(PinButton));
			}
		}

		inline void AddModule(const std::string& label, const Color<uint8_t>& color, bool& toggled, std::function<void(bool)> onClick, bool isLastModule = false)
		{
			constexpr float MODULE_HEIGHT = 50.0f;
			constexpr float PADDING_X = 2.0f;

			auto element = std::make_unique<Module>(
				ui, tempPos, Vector2<float>{ width - (PADDING_X * 2.0f), MODULE_HEIGHT },
				label, color, toggled, onClick, (isLastModule) ? sectionRadius : 0.0f
			);

			items.push_back(std::move(element));
		}

		inline void AddToggle(const std::string& label, const Color<uint8_t>& color, bool& toggled, bool isLastModule = false)
		{
			constexpr float MODULE_HEIGHT = 50.0f;
			constexpr float PADDING_X = 2.0f;

			auto element = std::make_unique<Button>(
				ui, tempPos, Vector2<float>{ width - (PADDING_X * 2.0f), MODULE_HEIGHT },
				label, color, toggled, nullptr, (isLastModule) ? sectionRadius : 0.0f
			);

			items.push_back(std::move(element));
		}

		inline void AddDivider(const std::string& label)
		{
			constexpr float DIVIDER_HEIGHT = 20.0f;
			constexpr float PADDING_X = 2.0f;

			auto element = std::make_unique<Divider>(
				ui, tempPos, 
				Vector2<float>{
					width - (PADDING_X * 2.0f), 
					(label != "") ? DIVIDER_HEIGHT : DIVIDER_HEIGHT / 4.0f
				}, label, color
			);

			items.push_back(std::move(element));
		}

		inline void Render()
		{
			if ((!ui->isWindowVisible || !visible) && !isPinned)
				return;

			height = CalculateHeight();

			HandleDragging(*ui);

			RoundedRect background(*ui, position, { width, height }, sectionRadius, color);

			Label titleLabel(
				*ui, { position.x + width / 16.0f, position.y + 15.0f },
				title, ui->font_16, { 210, 210, 210, 255 }
			);
			
			RenderModifiers();

			if (isMinimized)
				return;

			RenderItems();
		}

	};

	inline Section* Section::draggedSection = nullptr;
	inline Vector2<float> Section::dragOffset = { 0.0f, 0.0f };
}
