/**
 *  @author David Gonzalez Ledesma
 **/

#include "Billboard.h"
#include <../glm/gtc/matrix_transform.hpp>
#include "Vertex.h"
#include "State.h"

Billboard::Billboard(const Material& _oMaterial) : m_oMaterial(_oMaterial)
{
  glm::vec4 vColor(1.f, 1.f, 1.f, 1.f);
  glm::vec3 vNormal(0.f, 0.f, 1.f);
  std::vector<Vertex> lVertex = {
    Vertex(glm::vec3(-0.5f, 0.5f, 0.f), vColor, glm::ivec2(0, 0), vNormal),
    Vertex(glm::vec3(0.5f, 0.5f, 0.f), vColor, glm::ivec2(1, 0), vNormal),
    Vertex(glm::vec3(0.5f, -0.5f, 0.f), vColor, glm::ivec2(1, 1), vNormal),
    Vertex(glm::vec3(-0.5f, -0.5f, 0.f), vColor, glm::ivec2(0, 1), vNormal)
  };
  std::vector<uint16_t> lIndex = { 0, 1, 2, 2, 3, 0 };
  m_pBuffer = new Buffer(lVertex, lIndex);
  m_vSize = glm::vec2(1.f, 1.f);
  m_fSpin = 0.f;
  const std::shared_ptr<Texture> oTexture = m_oMaterial.GetTexture();
  if (oTexture != nullptr)
  {
    m_vSize = oTexture->GetSize();
  }
}

Billboard::~Billboard()
{
  delete m_pBuffer;
  m_pBuffer = nullptr;
}

const Material& Billboard::GetMaterial() const
{
  return m_oMaterial;
}

Material& Billboard::GetMaterial()
{
  return m_oMaterial;
}

const glm::vec2& Billboard::GetSize() const
{
  return m_vSize;
}

float Billboard::GetSpin() const
{
  return m_fSpin;
}

void Billboard::SetSize(const glm::vec2& _vSize)
{
  m_vSize = _vSize;
}

void Billboard::SetSpin(float _fSpin)
{
  m_fSpin = _fSpin;
}

void Billboard::Draw()
{
  // Translation
  glm::vec3 vCameraPos(glm::inverse(State::m_mView) * glm::vec4(0.f, 0.f, 0.f, 1.f));
  glm::vec3 vPos = GetPosition();
  glm::mat4 mT = glm::mat4(1.f);
  glm::vec3 vUp(0.f, 1.f, 0.f);
  glm::vec3 vForward = glm::normalize(vCameraPos - vPos);
  glm::vec3 vRight = glm::normalize(glm::cross(vUp, vForward));
  vUp = glm::cross(vForward, vRight);
  mT[0] = glm::vec4(vRight, 0.f);
  mT[1] = glm::vec4(vUp, 0.f);
  mT[2] = glm::vec4(vForward, 0.f);
  mT = glm::translate(mT, vPos);
  // Rotation
  glm::mat4 mR = glm::rotate(glm::mat4(1.f), m_fSpin, glm::vec3(0.f, 0.f, 1.f));
  // Scale
  glm::mat4 mS = glm::scale(glm::mat4(1.f), glm::vec3(m_vSize, 0.f) * GetScale());
  State::m_mModel = mT * mR * mS;
  m_oMaterial.Prepare();
  m_pBuffer->Draw(*m_oMaterial.GetShader().get());
}
