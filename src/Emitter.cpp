/**
 *  @author David Gonzalez Ledesma
 **/

#include "Emitter.h"
#include <time.h>
#include <../glm/gtc/random.hpp>

Emitter::Emitter(const Material& _oMaterial, bool _bAutofade) : m_oMaterial(_oMaterial), m_bAutoFade(_bAutofade)
{
  m_bEmit = false;
  m_fRateMin = 0.f;
  m_fRateMax = 0.f;
  m_fSpinVelMin = 0.f;
  m_fSpinVelMax = 0.f;
  m_fScaleMin = 1.f;
  m_fScaleMax = 1.f;
  m_fLifetimeMin = 0.f;
  m_fLifetimeMax = 0.f;
  m_vVelMin = glm::vec3();
  m_vVelMax = glm::vec3();
  m_vColorMin = glm::vec4(1.f, 1.f, 1.f, 1.f);
  m_vColorMax = glm::vec4(1.f, 1.f, 1.f, 1.f);
  m_fParticlesToEmit = 0.f;
  // It inits a rand seed
  std::srand(static_cast<unsigned int>(time(nullptr)));
}

Emitter::~Emitter()
{
  m_lParticle.clear();
}

void Emitter::SetRateRange(float _fMin, float _fMax)
{
  m_fRateMin = _fMin;
  m_fRateMax = _fMax;
}

void Emitter::SetVelocityRange(const glm::vec3& _vMin, const glm::vec3& _vMax)
{
  m_vVelMin = _vMin;
  m_vVelMax = _vMax;
}

void Emitter::SetSpinVelocityRange(float _fMin, float _fMax)
{
  m_fSpinVelMin = _fMin;
  m_fSpinVelMax = _fMax;
}

void Emitter::SetScaleRange(float _fMin, float _fMax)
{
  m_fScaleMin = _fMin;
  m_fScaleMax = _fMax;
}

void Emitter::SetLifetimeRange(float _fMin, float _fMax)
{
  m_fLifetimeMin = _fMin;
  m_fLifetimeMax = _fMax;
}

void Emitter::SetColorRange(const glm::vec4& _vMin, const glm::vec4& _vMax)
{
  m_vColorMin = _vMin;
  m_vColorMax = _vMax;
}

void Emitter::Emit(bool _bEnable)
{
  m_bEmit = _bEnable;
}

bool Emitter::IsEmitting() const
{
  return m_bEmit;
}

void Emitter::Update(float _fDeltaTime)
{
  if (m_bEmit)
  {
    m_fParticlesToEmit += glm::linearRand(m_fRateMin, m_fRateMax);
    int iParticlesToEmit = static_cast<int>(m_fParticlesToEmit);
    m_fParticlesToEmit -= iParticlesToEmit;
    for (int iIndex = 0; iIndex < iParticlesToEmit; ++iIndex)
    {
      glm::vec3 vVel = glm::linearRand(m_vVelMin, m_vVelMax);
      float fSpinVel = glm::linearRand(m_fSpinVelMin, m_fSpinVelMax);
      float fLifetime = glm::linearRand(m_fLifetimeMin, m_fLifetimeMax);
      std::shared_ptr<Particle> pParticle = std::make_shared<Particle>(m_oMaterial, vVel, fSpinVel, fLifetime, m_bAutoFade);
      pParticle->SetPosition(GetPosition());
      float fScale = glm::linearRand(m_fScaleMin, m_fScaleMax);
      pParticle->SetScale(glm::vec3(fScale, fScale, 1.f));
      glm::vec4 vColor = glm::linearRand(m_vColorMin, m_vColorMax);
      m_oMaterial.SetColor(vColor);
      m_lParticle.push_back(pParticle);
    }
  }
  std::list<std::shared_ptr<Particle>>::iterator it = m_lParticle.begin();
  while (it != m_lParticle.end())
  {
    (*it)->Update(_fDeltaTime);
    if ((*it)->GetRemainingLifetime() == 0)
    {
      it = m_lParticle.erase(it);
    }
    else
    {
      ++it;
    }
  }
}

void Emitter::Draw()
{
  for (std::shared_ptr<Particle> pParticle : m_lParticle)
  {
    pParticle->Draw();
  }
}
