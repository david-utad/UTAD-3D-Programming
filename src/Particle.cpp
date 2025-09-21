/**
 *  @author David Gonzalez Ledesma
 **/

#include "Particle.h"

Particle::Particle(const Material& _oMaterial, const glm::vec3& _vVel, float _fSpinVel, float _fLifetime, bool _bAutofade) :
  Billboard(_oMaterial),
  m_vVel(_vVel),
  m_fSpinVel(_fSpinVel),
  m_fLifetime(_fLifetime),
  m_fRemainingLifetime(_fLifetime),
  m_bAutoFade(_bAutofade)
{
  m_fMaterialAlpha = _oMaterial.GetColor().a;
}

Particle::~Particle()
{

}

float Particle::GetRemainingLifetime() const
{
  return m_fRemainingLifetime;
}

void Particle::Update(float _fDeltaTime)
{
  m_fRemainingLifetime = fmax(m_fRemainingLifetime - _fDeltaTime, 0.f);
  SetPosition(GetPosition() + (m_vVel * _fDeltaTime));
  SetSpin(GetSpin() + (m_fSpinVel * _fDeltaTime));
  if (m_bAutoFade && (m_fLifetime > 0.f))
  {
    Material oMaterial = GetMaterial();
    glm::vec4 vColor = oMaterial.GetColor();
    // It takes in account the original material alpha
    vColor.a = m_fMaterialAlpha * (m_fRemainingLifetime / m_fLifetime);
    oMaterial.SetColor(vColor);
  }
}
