#include "Scene.h"

Scene::Scene()
{
	// TODO: This needs to load from something
}

void Scene::add_object(std::shared_ptr<GameObject> obj)
{
	_objects.push_back(obj);
}

void Scene::remove_object(std::shared_ptr<GameObject> obj)
{
	// TODO: Make this less likely to delete the wrong thing
	for (size_t i = 0; i < _objects.size(); ++i)
	{
		if (_objects[i]->id == obj->id) _objects.erase(_objects.begin() + i);
	}
}


