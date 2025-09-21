/**
 *  @author David Gonzalez Ledesma
 **/

#pragma once
#include <memory>
#include "Shader.h"
#include "Texture.h"

class Material
{
public:
  enum EBlendMode {
    BLEND_SOLID,
    BLEND_ALPHA,
    BLEND_ADD,
    BLEND_MUL
  };

private:
  std::shared_ptr<Shader> m_pShader;
  std::shared_ptr<Texture> m_pTexture;
  glm::vec4 m_vColor;
  uint8_t m_uShininess;
  EBlendMode m_eBlendMode;
  bool m_bLighting, m_bCulling, m_bDepthWrite;

public:
  Material(const std::shared_ptr<Texture>& _pTexture = nullptr, const std::shared_ptr<Shader>& _pShader = nullptr);
  virtual ~Material();
  
  const std::shared_ptr<Shader>& GetShader() const;
  std::shared_ptr<Shader>& GetShader();
  const std::shared_ptr<Texture>& GetTexture() const;
  const glm::vec4& GetColor() const;
  uint8_t GetShininess() const;
  /**
   * They return the draw mode in the material
   */
  EBlendMode GetBlendMode() const;
  bool GetLighting() const;
  bool GetCulling() const;
  bool GetDepthWrite() const;

  void SetShader(const std::shared_ptr<Shader>& _pShader);
  void SetTexture(const std::shared_ptr<Texture>& _pTexture);
  void SetColor(const glm::vec4& _vColor);
  void SetShininess(uint8_t _uShininess);
  /**
   * They set the draw mode in the material (blend mode, lighting, culling and depth write)
   */
  void SetBlendMode(EBlendMode _eBlendMode);
  void SetLighting(bool _bEnable);
  void SetCulling(bool _bEnable);
  void SetDepthWrite(bool _bEnable);

  void Prepare();
};

