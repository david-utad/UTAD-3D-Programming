/**
 *  @author David Gonzalez Ledesma
 **/

#include "Material.h"
#include <./GL/glew.h>
#include <../glm/gtc/matrix_transform.hpp>
#include "State.h"
#include "Light.h"

Material::Material(const std::shared_ptr<Texture>& _pTexture, const std::shared_ptr<Shader>& _pShader) : m_pTexture(_pTexture)
{
  if (_pShader != nullptr)
  {
    m_pShader = _pShader;
  }
  else
  {
    m_pShader = State::m_pDefaultShader;
  }
  m_vColor = glm::vec4(1.f, 1.f, 1.f, 1.f);
  m_uShininess = 0;
  m_eBlendMode = Material::EBlendMode::BLEND_SOLID;
  m_bLighting = true;
  m_bCulling = false;
  m_bDepthWrite = true;
}

Material::~Material()
{

}

const std::shared_ptr<Shader>& Material::GetShader() const
{
  if (State::m_pOverrideShader != nullptr)
  {
    return State::m_pOverrideShader;
  }
  return m_pShader;
}

std::shared_ptr<Shader>& Material::GetShader()
{
  if (State::m_pOverrideShader != nullptr)
  {
    return State::m_pOverrideShader;
  }
  return m_pShader;
}

const std::shared_ptr<Texture>& Material::GetTexture() const
{
  return m_pTexture;
}

const glm::vec4& Material::GetColor() const
{
  return m_vColor;
}

uint8_t Material::GetShininess() const
{
  return m_uShininess;
}

Material::EBlendMode Material::GetBlendMode() const
{
  return m_eBlendMode;
}

bool Material::GetLighting() const
{
  return m_bLighting;
}

bool Material::GetCulling() const
{
  return m_bCulling;
}

bool Material::GetDepthWrite() const
{
  return m_bDepthWrite;
}

void Material::SetShader(const std::shared_ptr<Shader>& _pShader)
{
  m_pShader = _pShader;
}

void Material::SetTexture(const std::shared_ptr<Texture>& _pTexture)
{
  m_pTexture = _pTexture;
}

void Material::SetColor(const glm::vec4& _vColor)
{
  m_vColor = _vColor;
}

void Material::SetShininess(uint8_t _uShininess)
{
  m_uShininess = _uShininess;
}

void Material::SetBlendMode(Material::EBlendMode _eBlendMode)
{
  m_eBlendMode = _eBlendMode;
}

void Material::SetLighting(bool _bEnable)
{
  m_bLighting = _bEnable;
}

void Material::SetCulling(bool _bEnable)
{
  m_bCulling = _bEnable;
}

void Material::SetDepthWrite(bool _bEnable)
{
  m_bDepthWrite = _bEnable;
}

void Material::Prepare()
{
  glm::mat4 mMV = State::m_mView * State::m_mModel;
  if (State::m_pOverrideShader != nullptr)
  {
    State::m_pOverrideShader->Use();
    State::m_pOverrideShader->SetMatrix(State::m_pOverrideShader->GetLocation("mMV"), mMV);
    State::m_pOverrideShader->SetMatrix(State::m_pOverrideShader->GetLocation("mProj"), State::m_mProjection);
  }
  else
  {
    m_pShader->Use();
    int iUseTexture = 0;
    if (m_pTexture != nullptr)
    {
      iUseTexture = 1;
      glActiveTexture(GL_TEXTURE1);
      m_pTexture->Bind();
    }
    m_pShader->SetInt(m_pShader->GetLocation("iUseTexture"), iUseTexture);
    m_pShader->SetInt(m_pShader->GetLocation("sDiffuse"), 1);
    m_pShader->SetMatrix(m_pShader->GetLocation("mMV"), mMV);
    m_pShader->SetMatrix(m_pShader->GetLocation("mProj"), State::m_mProjection);
    glm::mat4 mNormal = glm::transpose(glm::inverse(mMV));
    m_pShader->SetMatrix(m_pShader->GetLocation("mNormal"), mNormal);
    m_pShader->SetMatrix(m_pShader->GetLocation("mDepthBias"), State::m_mDepthBias * State::m_mModel);
    m_pShader->SetInt(m_pShader->GetLocation("iUseShadows"), State::m_bShadows ? 1 : 0);
    m_pShader->SetInt(m_pShader->GetLocation("sDepth"), 0);
    m_pShader->SetVec4(m_pShader->GetLocation("oMaterial.vDiffuseColor"), m_vColor);
    m_pShader->SetInt(m_pShader->GetLocation("oMaterial.iShininess"), m_uShininess);
    if (m_bLighting)
    {
      m_pShader->SetVec3(m_pShader->GetLocation("vAmbient"), State::m_vAmbient);
      m_pShader->SetInt(m_pShader->GetLocation("lLightSize"), static_cast<int>(State::m_lLight.size()));
      for (uint32_t uIndex = 0; uIndex < State::m_lLight.size(); ++uIndex)
      {
        std::shared_ptr<Light> pLight = State::m_lLight[uIndex];
        pLight->Prepare(uIndex, m_pShader);
      }
    }
    switch (m_eBlendMode)
    {
    case Material::EBlendMode::BLEND_SOLID:
      glBlendFunc(GL_ONE, GL_ZERO);
      break;
    case Material::EBlendMode::BLEND_ALPHA:
      glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
      break;
    case Material::EBlendMode::BLEND_ADD:
      glBlendFunc(GL_SRC_ALPHA, GL_ONE);
      break;
    case Material::EBlendMode::BLEND_MUL:
      glBlendFunc(GL_DST_COLOR, GL_ZERO);
      break;
    }
    glDisable(GL_CULL_FACE);
    if (m_bCulling)
    {
      glEnable(GL_CULL_FACE);
    }
    glDepthMask(m_bDepthWrite);
  }
}
