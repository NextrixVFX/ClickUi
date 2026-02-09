#pragma once

#include <includes.h>

using namespace UI::Primitives;

namespace UI::Elements
{
	class Image : public Base
	{
	private:
		inline static std::unordered_map<std::string, SDL_Texture*> textureCache;

	public:
		std::string imagePath;
		SDL_Texture* imageTexture = nullptr;
		double& angle;
		bool clickthru;

		Image(ClickUI* _ui, Vector2<float>& _position, const Vector2<float>& _size,
			const std::string& _imagePath, bool& _toggled, double& _angle, 
			const Color<uint8_t>& _tint = { 255, 255, 255, 255 }, std::function<void(bool)> _onClick = {}, int zOrder = 0, bool _isClickthru = true)
			: Base(_ui, _position, _size, _tint, _toggled, _onClick, zOrder), imagePath(_imagePath), angle(_angle), clickthru(_isClickthru)
		{
			if (textureCache.find(imagePath) != textureCache.end())
			{
				imageTexture = textureCache[imagePath];
				return;
			}

			const char* basePath = SDL_GetBasePath(); // todo
			std::string fullPath = std::string(basePath) + "assets/" + imagePath;

			SDL_Surface* tempSurface = SDL_LoadBMP(fullPath.c_str());

			if (!tempSurface)
			{
				SDL_Log("Failed to load image: %s - %s", fullPath.c_str(), SDL_GetError());
				return;
			}

			SDL_Surface* imageSurface = SDL_ScaleSurface(
				tempSurface,
				static_cast<int>(width),
				static_cast<int>(height),
				SDL_SCALEMODE_NEAREST
			);

			SDL_DestroySurface(tempSurface);

			if (!imageSurface)
			{
				SDL_Log("Failed to scale image: %s", SDL_GetError());
				return;
			}

			imageTexture = SDL_CreateTextureFromSurface(ui->renderer, imageSurface);
			SDL_DestroySurface(imageSurface);

			if (!imageTexture)
			{
				SDL_Log("Failed to create texture: %s", SDL_GetError());
				return;
			}

			textureCache[imagePath] = imageTexture;
		}

		void Render() override
		{
			if (!visible || !imageTexture)
				return;

			HandleMouse();

			SDL_FRect destRect = {
				position.x, position.y,
				width, height
			};

			if (!clickthru)
				ui->AddClickableRegion(destRect);

			SDL_SetTextureColorMod(imageTexture, color.r, color.g, color.b);
			SDL_SetTextureAlphaMod(imageTexture, color.a);
			SDL_RenderTextureRotated(ui->renderer, imageTexture, nullptr, &destRect, angle, nullptr, SDL_FLIP_NONE);
		}

		static void ClearCache(SDL_Renderer* renderer)
		{
			for (auto& pair : textureCache)
			{
				SDL_DestroyTexture(pair.second);
			}
			textureCache.clear();
		}
	};
}
