#pragma once

#include <vector>
#include <memory>
#include <string>
#include "GameObject.h"

class Scene
{
public:
	Scene();
	~Scene();

	// Add/Remove objects from scene
	void add_object(std::shared_ptr<GameObject> obj);
	void remove_object(std::shared_ptr<GameObject> obj);

	// Call each frame by engine
	void update(float deltatime);
	void render();

	// Initialise
	void load();

	// Find objects by tag or id
	std::vector<std::shared_ptr<GameObject>> get_objects_by_tag(const std::string& tag) const;

	void load_from_file(const std::string& path);

private:
	std::vector<std::shared_ptr<GameObject>> _objects;
};
