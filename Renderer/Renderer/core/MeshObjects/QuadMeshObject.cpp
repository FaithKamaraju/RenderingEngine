#include "QuadMeshObject.h"
#include "core/Mesh/Model.h"

RE::QuadMeshObject::QuadMeshObject(float sizeX, float sizeY)
    : sizeX(sizeX), sizeY(sizeY)
{
    m_model = new Model("Resources/Models/BrickWall_NormalMapping/Quad.gltf");
    this->setScale(sizeX, 1.f, sizeY);

}

RE::QuadMeshObject::~QuadMeshObject()
{
    delete m_model;
}

void RE::QuadMeshObject::beginPlay()
{
}

void RE::QuadMeshObject::tick(float deltaTime)
{
}

void RE::QuadMeshObject::processInput(float deltaTime)
{
}
