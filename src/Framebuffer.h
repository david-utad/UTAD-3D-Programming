/**
 *  @author David Gonzalez Ledesma
 **/

#pragma once
#include <memory>
#include "Texture.h"

class Framebuffer
{
private:
  uint32_t m_uBufferId;
  std::shared_ptr<Texture> m_pColorTex, m_pDepthTex;

public:
  Framebuffer(const std::shared_ptr<Texture>& _pColorTex, const std::shared_ptr<Texture>& _pDepthTex);
  virtual ~Framebuffer();

  const std::shared_ptr<Texture>& GetColorTexture() const;
  const std::shared_ptr<Texture>& GetDepthTexture() const;
  
  void Bind() const;
  static void BindScreen();
};