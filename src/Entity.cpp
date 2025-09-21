/**
 *  @author David Gonzalez Ledesma
 **/

#include "Entity.h"

Entity::Entity() : m_vPos(glm::vec3()), m_vRot(glm::vec3()), m_vScale(glm::vec3(1.f))
{

}

Entity::~Entity()
{

}

const glm::vec3& Entity::GetPosition() const
{
  return m_vPos;
}

const glm::vec3& Entity::GetRotation() const
{
  return m_vRot;
}

const glm::vec3& Entity::GetScale() const
{
  return m_vScale;
}

void Entity::SetPosition(const glm::vec3& _vPos)
{
  m_vPos = _vPos;
}

void Entity::SetRotation(const glm::vec3& _vRot)
{
  m_vRot = _vRot;
}

void Entity::SetScale(const glm::vec3& _vScale)
{
  m_vScale = _vScale;
}

void Entity::Update(float _fDeltaTime)
{

}

void Entity::Draw()
{

}
