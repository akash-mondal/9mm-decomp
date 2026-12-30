// gameswf_scene_node.h

// A node of the 3D scene that shows a character on a surface.

#ifndef GAMESWF_SCENE_NODE_H
#define GAMESWF_SCENE_NODE_H

namespace gameswf
{
	struct character;

	struct scene_node
	{
		// maps the mouse position from our surface into the character
		void	get_local_mouse(character* ch, float& x, float& y);

		// mouse position in pixels of the movie on our surface
		void	get_world_mouse(int& x, int& y);
	};
}

#endif
