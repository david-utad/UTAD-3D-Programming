/**
 *  @author David Gonzalez Ledesma
 **/

#pragma once
#include <list>
#include <memory>
#include "Entity.h"
#include "Material.h"
#include "Particle.h"

class Emitter : public Entity
{
private:
  Material m_oMaterial;
  bool m_bAutoFade, m_bEmit;
  float m_fRateMin, m_fRateMax, m_fSpinVelMin, m_fSpinVelMax, m_fScaleMin, m_fScaleMax, m_fLifetimeMin, m_fLifetimeMax;
  glm::vec3 m_vVelMin, m_vVelMax;
  glm::vec4 m_vColorMin, m_vColorMax;
  float m_fParticlesToEmit;
  std::list<std::shared_ptr<Particle>> m_lParticle;

public:
  Emitter(const Material& _oMaterial, bool _bAutofade = true);
  virtual ~Emitter();
  
  void SetRateRange(float _fMin, float _fMax);
  void SetVelocityRange(const glm::vec3& _vMin, const glm::vec3& _vMax);
  void SetSpinVelocityRange(float _fMin, float _fMax);
  void SetScaleRange(float _fMin, float _fMax);
  void SetLifetimeRange(float _fMin, float _fMax);
  void SetColorRange(const glm::vec4& _vMin, const glm::vec4& _vMax);
  
  void Emit(bool _bEnable);
  bool IsEmitting() const;
  
  virtual void Update(float _fDeltaTime) override;
  virtual void Draw() override;
};

