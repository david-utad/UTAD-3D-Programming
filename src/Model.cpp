/**
 *  @author David Gonzalez Ledesma
 **/

#include "Model.h"
#include <../glm/gtc/matrix_transform.hpp>
#include "State.h"

Model::Model(const std::shared_ptr<Mesh>& _pMesh) : Entity(), m_pMesh(_pMesh)
{

}

void Model::Draw()
{
  // Translation
  glm::mat4 mT = glm::translate(glm::mat4(1.f), GetPosition());
  // Rotation
  glm::vec3 vRot = GetRotation();
  glm::mat4 mYaw = glm::rotate(glm::mat4(1.f), vRot.y, glm::vec3(0.f, 1.f, 0.f));
  glm::mat4 mPitch = glm::rotate(glm::mat4(1.f), vRot.x, glm::vec3(1.f, 0.f, 0.f));
  glm::mat4 mRoll = glm::rotate(glm::mat4(1.f), vRot.z, glm::vec3(0.f, 0.f, 1.f));
  glm::mat4 mR = mYaw * mPitch * mRoll;
  // Scale
  glm::mat4 mS = glm::scale(glm::mat4(1.f), GetScale());
  State::m_mModel = mT * mR * mS;
  m_pMesh->Draw();
}
