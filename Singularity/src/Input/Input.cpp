#include "Input.h"

namespace Singularity
{
	static int ToIndex(Uint8 sdlButton)
	{
		switch (sdlButton)
		{
		case SDL_BUTTON_LEFT: return static_cast<int>(MouseButton::Left);
		case SDL_BUTTON_MIDDLE: return static_cast<int>(MouseButton::Middle);
		case SDL_BUTTON_RIGHT: return static_cast<int>(MouseButton::Right);
		default: return -1;
		}
	}

	void Input::BeginFrame()
	{
		_keysPressed.clear();
		_mouseDeltaX = 0;
		_mouseDeltaY = 0;
		_wheelDelta = 0.0f;
		_resized = false;
		_droppedFile.clear();
	}

	void Input::HandleEvent(const SDL_Event& event)
	{
		switch (event.type)
		{
		case SDL_QUIT:
			_quit = true;
			break;
		case SDL_KEYDOWN:
			if (!event.key.repeat)
				_keysPressed.insert(event.key.keysym.sym);
			_keysDown.insert(event.key.keysym.sym);
			break;
		case SDL_KEYUP:
			_keysDown.erase(event.key.keysym.sym);
			break;
		case SDL_MOUSEMOTION:
			_mouseX = event.motion.x;
			_mouseY = event.motion.y;
			_mouseDeltaX += event.motion.xrel;
			_mouseDeltaY += event.motion.yrel;
			break;
		case SDL_MOUSEBUTTONDOWN:
		case SDL_MOUSEBUTTONUP:
		{
			int index = ToIndex(event.button.button);
			if (index >= 0)
				_mouseDown[index] = (event.type == SDL_MOUSEBUTTONDOWN);
			break;
		}
		case SDL_MOUSEWHEEL:
			_wheelDelta += event.wheel.preciseY;
			break;
		case SDL_DROPFILE:
			if (event.drop.file)
			{
				_droppedFile = event.drop.file;
				SDL_free(event.drop.file);
			}
			break;
		case SDL_WINDOWEVENT:
			if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
			{
				_resized = true;
				_windowWidth = event.window.data1;
				_windowHeight = event.window.data2;
			}
			break;
		default:
			break;
		}
	}
}
