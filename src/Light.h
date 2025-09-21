/**
 *  @author David Gonzalez Ledesma
 **/

#pragma once
#include <../glm/glm.hpp>
#include <memory>
#include "Entity.h"
#include "Shader.h"

class Light : public Entity
{
public:
  enum ELightType {
    DIRECTIONAL,
    POINT
  };

private:
  ELightType m_eLightType;
  glm::vec3 m_vColor;
  float m_fLinearAtt;

public:
  Light(ELightType _eLightType, const glm::vec3& _vColor = glm::vec3(1.f, 1.f, 1.f), float _fLinearAtt = 0.f);
  virtual ~Light();

  ELightType GetType() const;
  const glm::vec3& GetColor() const;
  float GetLinearAttenuation() const;

  void SetType(ELightType _eLightType);
  void SetColor(const glm::vec3& _vColor);
  void SetLinearAttenuation(float _fLinearAtt);

  /**
   * It assigns the light associated to _iIndex in the program _pShader.
   * @param _iIndex light index
   * @param _pShader shader program.
   */
  void Prepare(int _iIndex, std::shared_ptr<Shader>& _pShader) const;
};