#pragma once

#include <includes.h>

using namespace UI::Primitives;

namespace UI::Elements
{
	class Label
	{
	public:
		Color<uint8_t> color;
		Vector2<float> position;
		std::string text;
		TTF_Font* font;
		float width = 0.0f, height = 0.0f; // Initialize to zero

		Label(ClickUI& ui, const Vector2<float>& _position, std::string _text,
			TTF_Font* _font, const Color<uint8_t>& _color)
			: position(_position), text(_text), font(_font), color(_color)
		{
			if (!font) return;

			// Render text to surface
			SDL_Color textColor = { color.r, color.g, color.b, color.a };
			SDL_Surface* textSurface = TTF_RenderText_Blended(font, text.c_str(), text.length(), textColor);

			if (!textSurface) return;

			width = static_cast<float>(textSurface->w);
			height = static_cast<float>(textSurface->h);

			// Create texture from surface
			SDL_Texture* textTexture = SDL_CreateTextureFromSurface(ui.renderer, textSurface);
			SDL_DestroySurface(textSurface);

			if (!textTexture) return;

			// Render the text
			SDL_FRect destRect = {
				position.x, position.y,
				width, height
			};

			SDL_RenderTexture(ui.renderer, textTexture, nullptr, &destRect);

			//ui.AddClickableRegion(destRect);

			SDL_DestroyTexture(textTexture);
		}
	};

}