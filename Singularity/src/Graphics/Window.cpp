#include "Window.h"
#include <GL/glew.h>
#include <iostream>
#include <stdexcept>

namespace Singularity
{
	Window::Window(int width, int height, const std::string& title)
		: _width(width), _height(height), _isClosed(false)
	{
		if (SDL_Init(SDL_INIT_VIDEO) != 0)
			throw std::runtime_error(std::string("Failed to initialize SDL: ") + SDL_GetError());

		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
		SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
		SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
		SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
		SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 8);
		SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
		SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

		_window = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
			width, height, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
		if (!_window)
			throw std::runtime_error(std::string("Failed to create window: ") + SDL_GetError());

		_glContext = SDL_GL_CreateContext(_window);
		if (!_glContext)
			throw std::runtime_error(std::string("Failed to create OpenGL context: ") + SDL_GetError());

		SDL_GL_SetSwapInterval(1);

		glewExperimental = GL_TRUE;
		GLenum status = glewInit();
		if (status != GLEW_OK)
			throw std::runtime_error("Failed to initialize GLEW");
		glGetError();

		SDL_GL_GetDrawableSize(_window, &_width, &_height);
		glViewport(0, 0, _width, _height);

		glEnable(GL_DEPTH_TEST);
		glEnable(GL_CULL_FACE);
		glCullFace(GL_BACK);

		std::cout << "OpenGL " << glGetString(GL_VERSION) << std::endl;
	}

	void Window::Update()
	{
		SDL_GL_SwapWindow(_window);

		_input.BeginFrame();
		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			if (_eventHook)
				_eventHook(event);
			_input.HandleEvent(event);
		}

		if (_input.QuitRequested())
			_isClosed = true;

		if (_input.WasResized())
		{
			SDL_GL_GetDrawableSize(_window, &_width, &_height);
			glViewport(0, 0, _width, _height);
		}
	}

	void Window::Clear(float r, float g, float b, float a)
	{
		glClearColor(r, g, b, a);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}

	int Window::PointHeight() const
	{
		int w = 0, h = 0;
		SDL_GetWindowSize(_window, &w, &h);
		return h;
	}

	bool Window::IsClosed() const
	{
		return _isClosed;
	}

	Window::~Window()
	{
		SDL_GL_DeleteContext(_glContext);
		SDL_DestroyWindow(_window);
		SDL_Quit();
	}
}
