#pragma once
#include <SDL.h>
#include <string>
#include <unordered_set>

namespace Singularity
{
	enum class MouseButton { Left, Middle, Right };

	class Input
	{
	public:
		void BeginFrame();
		void HandleEvent(const SDL_Event& event);

		bool IsKeyDown(SDL_Keycode key) const { return _keysDown.count(key) != 0; }
		bool WasKeyPressed(SDL_Keycode key) const { return _keysPressed.count(key) != 0; }

		bool IsMouseDown(MouseButton button) const { return _mouseDown[static_cast<int>(button)]; }
		int MouseX() const { return _mouseX; }
		int MouseY() const { return _mouseY; }
		int MouseDeltaX() const { return _mouseDeltaX; }
		int MouseDeltaY() const { return _mouseDeltaY; }
		float WheelDelta() const { return _wheelDelta; }

		const std::string& DroppedFile() const { return _droppedFile; }

		bool QuitRequested() const { return _quit; }
		bool WasResized() const { return _resized; }
		int WindowWidth() const { return _windowWidth; }
		int WindowHeight() const { return _windowHeight; }

	private:
		std::unordered_set<SDL_Keycode> _keysDown;
		std::unordered_set<SDL_Keycode> _keysPressed;
		bool _mouseDown[3] = { false, false, false };
		int _mouseX = 0, _mouseY = 0;
		int _mouseDeltaX = 0, _mouseDeltaY = 0;
		float _wheelDelta = 0.0f;
		std::string _droppedFile;
		bool _quit = false;
		bool _resized = false;
		int _windowWidth = 0, _windowHeight = 0;
	};
}
