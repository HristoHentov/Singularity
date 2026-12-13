#pragma once

#include <functional>
#include <string>
#include <SDL.h>
#include "../Input/Input.h"

namespace Singularity
{
	class Window
	{
	public:
		Window(int width, int height, const std::string& title);
		virtual ~Window();

		void Update();
		void Clear(float r, float g, float b, float a);
		bool IsClosed() const;
		void Close() { _isClosed = true; }

		const Input& GetInput() const { return _input; }
		SDL_Window* Handle() const { return _window; }
		SDL_GLContext Context() const { return _glContext; }
		void SetEventHook(std::function<void(const SDL_Event&)> hook) { _eventHook = std::move(hook); }
		int Width() const { return _width; }
		int Height() const { return _height; }
		int PointHeight() const;
		float AspectRatio() const { return _height > 0 ? (float)_width / (float)_height : 1.0f; }

		Window(const Window&) = delete;
		Window& operator=(const Window&) = delete;

	private:
		SDL_Window* _window;
		SDL_GLContext _glContext;
		Input _input;
		std::function<void(const SDL_Event&)> _eventHook;
		int _width;
		int _height;
		bool _isClosed;
	};
}
