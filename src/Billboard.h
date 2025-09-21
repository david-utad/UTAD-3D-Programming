/**
 *  @author David Gonzalez Ledesma
 **/

#pragma once
#include "Entity.h"
#include "Material.h"
#include "Buffer.h"

class Billboard : public Entity
{
private:
  Material m_oMaterial;
  Buffer* m_pBuffer;
  glm::vec2 m_vSize;
  float m_fSpin;

public:
  Billboard(const Material& _oMaterial);
  virtual ~Billboard();

  const Material& GetMaterial() const;
  Material& GetMaterial();
  const glm::vec2& GetSize() const;
  float GetSpin() const;
  
  void SetSize(const glm::vec2& _vSize);
  void SetSpin(float _fSpin);
  
  virtual void Draw() override;
};

