/**
 *  @author David Gonzalez Ledesma
 **/

#pragma once
#include <../glm/glm.hpp>

class Entity
{
private:
  glm::vec3 m_vPos, m_vScale, m_vRot;

public:
  Entity();
  virtual ~Entity();

  const glm::vec3& GetPosition() const;
  const glm::vec3& GetRotation() const;
  const glm::vec3& GetScale() const;

  void SetPosition(const glm::vec3& _vPos);
  /**
   * It builds rotation quat from vec3.
   * @param _vRot vec3 with the rotation angles in the axis as values.
   */
  void SetRotation(const glm::vec3& _vRot);
  void SetScale(const glm::vec3& _vScale);

  virtual void Update(float _fDeltaTime);
  virtual void Draw();
};