/**
 *  @author David Gonzalez Ledesma
 **/

#pragma once
#include "Billboard.h"

class Particle : public Billboard
{
private:
  glm::vec3 m_vVel;
  float m_fSpinVel, m_fLifetime, m_fRemainingLifetime, m_fMaterialAlpha;
  bool m_bAutoFade;

public:
  Particle(const Material& _oMaterial, const glm::vec3& _vVel, float _fSpinVel, float _fLifetime, bool _bAutofade);
  virtual ~Particle();

  /**
   * It returns the particle's remaining life.
   */
  float GetRemainingLifetime() const;

  /**
   * It updates the particle's remaining life, spin and opacity.
   * @param _fDeltaTime time to subtract to the particle's life.
   */
  virtual void Update(float _fDeltaTime) override;
};

