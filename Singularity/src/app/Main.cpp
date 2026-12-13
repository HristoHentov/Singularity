#include <SDL.h>
#include <exception>
#include <iostream>
#include <string>
#include "Singularity.h"

static void PrintUsage(const char* program)
{
	std::cout << "Usage: " << program << " [model] [texture]\n"
		<< "  model      .obj, .stl, .ply, .gltf or .glb file to view (default: the bundled cube)\n"
		<< "  texture    image to apply (default: the bundled UV grid)\n"
		<< "\nControls:\n"
		<< "  Left drag                 orbit\n"
		<< "  Right/middle drag,\n"
		<< "  Shift + left drag         pan\n"
		<< "  Mouse wheel               zoom\n"
		<< "  F                         frame the model\n"
		<< "  R                         reset the view\n"
		<< "  1 / 2 / 3 / 4             wireframe / flat / smooth / textured\n"
		<< "  W                         toggle wireframe overlay\n"
		<< "  H                         show / hide the control panel\n"
		<< "  Arrow keys                move the light\n"
		<< "  [ / ]                     light intensity down / up\n"
		<< "  Esc                       quit" << std::endl;
}

static std::string ResourceDir()
{
	std::string base;
	if (char* path = SDL_GetBasePath())
	{
		base = path;
		SDL_free(path);
	}
	return base + "res/";
}

int main(int argc, char** argv)
{
	Singularity::ViewerOptions options;

	for (int i = 1; i < argc; ++i)
	{
		std::string arg = argv[i];
		if (arg == "-h" || arg == "--help")
		{
			PrintUsage(argv[0]);
			return 0;
		}
		if (arg == "-v" || arg == "--version")
		{
			std::cout << "Singularity " << SINGULARITY_VERSION << std::endl;
			return 0;
		}
	}

	options.resourceDir = ResourceDir();
	options.modelPath = argc > 1 ? argv[1] : options.resourceDir + "models/cube.obj";
	options.texturePath = argc > 2 ? argv[2] : options.resourceDir + "uv.jpg";

	try
	{
		Singularity::Singularity viewer(options);
		viewer.Run();
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return 1;
	}

	return 0;
}
