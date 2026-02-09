#pragma once

#include <includes.h>

using namespace UI::Primitives;

namespace UI::Elements
{
	class Rect
	{
	public:

		Color<uint8_t> color;
		Vector2<float> position;
		float width, height;

		Rect(ClickUI& ui, const Vector2<float>& _position, const Vector2<float>& _size, const Color<uint8_t>& _color)
			: position(_position), width(_size.x), height(_size.y), color(_color)
		{	

			SDL_SetRenderDrawColor(ui.renderer, color.r, color.g, color.b, color.a);
			
			SDL_FRect rect = {
				position.x, position.y,
				width, height
			};

			ui.AddClickableRegion(rect);
			SDL_RenderFillRect(ui.renderer, &rect);
		}

	};

	class RoundedRect
	{
	public:
		Color<uint8_t> color;
		Color<float> saturatedColor;
		Vector2<float> position;
		float width, height;
		float radius;

		RoundedRect(ClickUI& ui, const Vector2<float>& _position, const Vector2<float>& _size,
			float _radius, const Color<uint8_t>& _color, float parentRadius = 0.0f)
			: position(_position), width(_size.x), height(_size.y), radius(_radius), color(_color), saturatedColor(_color.normalize())
		{
			
			if (!parentRadius)
				parentRadius = radius;

			SDL_SetRenderDrawColor(ui.renderer, color.r, color.g, color.b, color.a);

			// Clamp radius to prevent overlap
			float maxRadius = std::min<float>(width, height) / 2.0f;
			radius = std::min<float>(radius, maxRadius);

			DrawRoundedRect(ui.renderer, parentRadius);

			SDL_FRect rect = {
				position.x, position.y,
				width, height
			};

			ui.AddClickableRegion(rect);
		}

	private:
		void AddCorner(std::vector<SDL_Vertex>& vertices, float cx, float cy, float r,
			float startAngle, float endAngle, int segments)
		{
			for (int i = 0; i <= segments; i++)
			{
				float angle = (startAngle + (endAngle - startAngle) * i / segments) * 3.14159265f / 180.0f;
				vertices.push_back(CreateVertex(cx + cos(angle) * r, cy + sin(angle) * r));
			}
		}

		SDL_Vertex CreateVertex(float x, float y)
		{
			SDL_Vertex v;
			v.position = { x, y };
			v.color = { saturatedColor.r, saturatedColor.g, saturatedColor.b, 0 };
			return v;
		}

		void DrawRoundedRect(SDL_Renderer* renderer, const float& parentRadius)
		{
			std::vector<SDL_Vertex> vertices;
			std::vector<int> indices;

			// Center point for triangle fan
			SDL_Vertex center;
			center.position = { position.x + width / 2, position.y + height / 2 };
			center.color = { saturatedColor.r, saturatedColor.g, saturatedColor.b, (float)color.a };

			int centerIdx = 0;
			vertices.push_back(center);

			constexpr int segmentsPerCorner = 8;

			// Top-left corner
			AddCorner(vertices, position.x + radius, position.y + radius, radius, 180, 270, segmentsPerCorner);

			// Top edge
			vertices.push_back(CreateVertex(position.x + width - radius, position.y));

			// Top-right corner
			AddCorner(vertices, position.x + width - radius, position.y + radius, radius, 270, 360, segmentsPerCorner);

			// Right edge
			vertices.push_back(CreateVertex(position.x + width, position.y + height - parentRadius));

			// Bottom-right corner
			AddCorner(vertices, position.x + width - parentRadius, position.y + height - parentRadius, parentRadius, 0, 90, segmentsPerCorner);

			// Bottom edge
			vertices.push_back(CreateVertex(position.x + parentRadius, position.y + height));

			// Bottom-left corner
			AddCorner(vertices, position.x + parentRadius, position.y + height - parentRadius, parentRadius, 90, 180, segmentsPerCorner);

			// Left edge
			vertices.push_back(CreateVertex(position.x, position.y + parentRadius));

			// Create triangle fan indices
			for (int i = 1; i < vertices.size(); i++)
			{
				indices.push_back(centerIdx);
				indices.push_back(i);
				indices.push_back((i % (vertices.size() - 1)) + 1);
			}

			SDL_RenderGeometry(renderer, nullptr, vertices.data(), vertices.size(),
				indices.data(), indices.size());
		}
	};
}