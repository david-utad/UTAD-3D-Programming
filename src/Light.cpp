/**
 *  @author David Gonzalez Ledesma
 **/

#include "Light.h"
#include "string"
#include "State.h"

Light::Light(ELightType _eLightType, const glm::vec3& _vColor, float _fLinearAtt) : Entity(),  m_eLightType(_eLightType), m_vColor(_vColor), m_fLinearAtt(_fLinearAtt)
{

}

Light::~Light()
{

}

Light::ELightType Light::GetType() const
{
  return m_eLightType;
}

const glm::vec3& Light::GetColor() const
{
  return m_vColor;
}

float Light::GetLinearAttenuation() const
{
  return m_fLinearAtt;
}

void Light::SetType(ELightType _eLightType)
{
  m_eLightType = _eLightType;
}

void Light::SetColor(const glm::vec3& _vColor)
{
  m_vColor = _vColor;
}

void Light::SetLinearAttenuation(float _fLinearAtt)
{
  m_fLinearAtt = _fLinearAtt;
}

void Light::Prepare(int _iIndex, std::shared_ptr<Shader>& _pShader) const
{
  std::string sList = "lLight[" + std::to_string(_iIndex) + "]";
  int ivPosLoc = _pShader->GetLocation((sList + ".vPos").c_str());
  glm::vec4 vPos(GetPosition(), 1.f);
  if (m_eLightType == Light::ELightType::POINT)
  {
    vPos = State::m_mView * vPos;
  }
  vPos.w = static_cast<float>(m_eLightType);
  _pShader->SetVec4(ivPosLoc, vPos);
  int ivColorLoc = _pShader->GetLocation((sList + ".vColor").c_str());
  _pShader->SetVec3(ivColorLoc, m_vColor);
  int ifLinearAttLoc = _pShader->GetLocation((sList + ".fLinearAtt").c_str());
  _pShader->SetFloat(ifLinearAttLoc, m_fLinearAtt);
  int ifConstantAttLoc = _pShader->GetLocation((sList + ".fConstantAtt").c_str());
  _pShader->SetFloat(ifConstantAttLoc, 1.f);
  int ifQuadraticAttLoc = _pShader->GetLocation((sList + ".fQuadraticAtt").c_str());
  _pShader->SetFloat(ifQuadraticAttLoc, 0.f);
}