#pragma once

#include "core/core.h"
#include "core/Object.h"


namespace RE {

	class Model;
	class RE_API QuadMeshObject : public Object
	{
	public:
		Model* m_model;
		float sizeX, sizeY;

		QuadMeshObject(float sizeX, float sizeY);

		~QuadMeshObject();

	private:

		virtual void beginPlay() override;
		virtual void tick(float deltaTime) override;
		virtual void processInput(float deltaTime) override;

		
	};
}


