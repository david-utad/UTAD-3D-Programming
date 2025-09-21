/**
 *  @author David Gonzalez Ledesma
 **/

#include "World.h"
#include <./GL/glew.h>
#include <../glm/gtc/matrix_transform.hpp>
#include "State.h"
#include "Framebuffer.h"
#include "Utils.h"

constexpr unsigned int DEPTH_TEX_SIZE = 1024;

World::World(const glm::vec3& _vAmbient) : m_vAmbient(_vAmbient), m_bIsShadowEnabeld(false)
{
  // Framebuffer
  std::shared_ptr<Texture> pDepthTex = std::make_shared<Texture>(DEPTH_TEX_SIZE, DEPTH_TEX_SIZE, true);
  std::shared_ptr<Framebuffer> pFramebuffer = std::make_shared<Framebuffer>(nullptr, pDepthTex);
  // Depth camera
  m_pDepthCamera = std::make_shared<Camera>();
  m_pDepthCamera->SetViewport(glm::ivec4(0, 0, DEPTH_TEX_SIZE, DEPTH_TEX_SIZE));
  m_pDepthCamera->SetFramebuffer(pFramebuffer);
  // Shadows shader
  std::string sVertexShadowsCode = Utils::ReadFile("./data/shaders/vertexShadows.glsl");
  std::string sFragmentShadowsCode = Utils::ReadFile("./data/shaders/fragmentShadows.glsl");
  m_pShadowsShader = std::make_shared<Shader>(sVertexShadowsCode.c_str(), sFragmentShadowsCode.c_str());
}

World::~World()
{
  m_lEntity.clear();
  m_lCamera.clear();
  m_lLight.clear();
}

void World::AddEntity(const std::shared_ptr<Entity>& _pEntity)
{
  std::shared_ptr<Camera> pCamera = std::dynamic_pointer_cast<Camera>(_pEntity);
  std::shared_ptr<Light> pLight = std::dynamic_pointer_cast<Light>(_pEntity);
  if (pCamera != nullptr)
  {
    m_lCamera.push_back(pCamera);
  }
  else if (pLight != nullptr)
  {
    m_lLight.push_back(pLight);
  }
  else
  {
    m_lEntity.push_back(_pEntity);
  }
}

void World::RemoveEntity(const std::shared_ptr<Entity>& _pEntity)
{
  std::shared_ptr<Camera> pCamera = std::dynamic_pointer_cast<Camera>(_pEntity);
  std::shared_ptr<Light> pLight = std::dynamic_pointer_cast<Light>(_pEntity);
  if (pCamera != nullptr)
  {
    m_lCamera.erase(std::remove(m_lCamera.begin(), m_lCamera.end(), pCamera));
  }
  else if (pLight != nullptr)
  {
    m_lLight.erase(std::remove(m_lLight.begin(), m_lLight.end(), pLight));
  }
  else
  {
    m_lEntity.erase(std::remove(m_lEntity.begin(), m_lEntity.end(), _pEntity));
  }
}

size_t World::GetNumEntities() const
{
  return m_lEntity.size();
}

const std::shared_ptr<Entity> World::GetEntity(size_t _iIndex) const
{
  std::shared_ptr<Entity> pEntity = nullptr;
  if ((_iIndex >= 0) && (_iIndex < m_lEntity.size()))
  {
    pEntity = m_lEntity[_iIndex];
  }
  return pEntity;
}

std::shared_ptr<Entity> World::GetEntity(size_t _iIndex)
{
  std::shared_ptr<Entity> pEntity = nullptr;
  if ((_iIndex >= 0) && (_iIndex < m_lEntity.size()))
  {
    pEntity = m_lEntity[_iIndex];
  }
  return pEntity;
}

const glm::vec3& World::GetAmbient() const
{
  return m_vAmbient;
}

void World::SetAmbient(const glm::vec3& _vAmbient)
{
  m_vAmbient = _vAmbient;
}

void World::SetShadows(bool _bEnable)
{
  m_bIsShadowEnabeld = _bEnable;
}

void World::SetDepthOrtho(float _fLeft, float _fRight, float _fBottom, float _fTop, float _fNear, float _fFar)
{
  m_pDepthCamera->SetProjection(glm::ortho(_fLeft, _fRight, _fBottom, _fTop, _fNear, _fFar));
}

void World::Update(float _fDeltaTime)
{
  for (std::shared_ptr<Entity> pEntity : m_lEntity)
  {
    pEntity->Update(_fDeltaTime);
  }
}

void World::Draw()
{
  // Shadows render
  if (m_bIsShadowEnabeld)
  {
    std::vector<std::shared_ptr<Light>>::iterator it = m_lLight.begin();
    while ((it != m_lLight.end()) && ((*it)->GetType() != Light::ELightType::DIRECTIONAL))
    {
      ++it;
    }
    if (it != m_lLight.end())
    {
      State::m_pOverrideShader = m_pShadowsShader;
      glm::vec3 vDir = glm::normalize((*it)->GetPosition());
      m_pDepthCamera->SetPosition((-vDir) * 60.f);
      m_pDepthCamera->SetRotation(glm::vec3(asin(vDir.y), atan2(-vDir.x, -vDir.z), 0.f));
      m_pDepthCamera->Prepare();

      for (std::shared_ptr<Entity> pEntity : m_lEntity)
      {
        pEntity->Draw();
      }
      glm::mat4 mBias = glm::mat4(
        0.5, 0.0, 0.0, 0.0,
        0.0, 0.5, 0.0, 0.0,
        0.0, 0.0, 0.5, 0.0,
        0.5, 0.5, 0.5, 1.0
      );
      State::m_mDepthBias = mBias * State::m_mProjection * State::m_mView;
      glActiveTexture(GL_TEXTURE0);
      m_pDepthCamera->GetFramebuffer()->GetDepthTexture()->Bind();
      State::m_pOverrideShader = nullptr;
    }
  }
  // Entities render
  State::m_bShadows = m_bIsShadowEnabeld;
  State::m_lLight = m_lLight;
  State::m_vAmbient = m_vAmbient;
  for (std::shared_ptr<Camera> pCamera : m_lCamera)
  {
    pCamera->Prepare();
  }
  for (std::shared_ptr<Entity> pEntity : m_lEntity)
  {
    pEntity->Draw();
  }
}
