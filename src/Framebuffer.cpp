/**
 *  @author David Gonzalez Ledesma
 **/

#include "FrameBuffer.h"
#include <./GL/glew.h>

Framebuffer::Framebuffer(const std::shared_ptr<Texture>& _pColorTex, const std::shared_ptr<Texture>& _pDepthTex) :
  m_pColorTex(_pColorTex), m_pDepthTex(_pDepthTex)
{
  glGenFramebuffers(1, &m_uBufferId);
  glBindFramebuffer(GL_FRAMEBUFFER, m_uBufferId);
  if (m_pColorTex != nullptr)
  {
    glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, _pColorTex->GetId(), 0);
  }
  else
  {
    glDrawBuffer(GL_NONE);
  }
  glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, _pDepthTex->GetId(), 0);
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

Framebuffer::~Framebuffer()
{
  glDeleteFramebuffers(1, &m_uBufferId);
  m_uBufferId = 0;
}

const std::shared_ptr<Texture>& Framebuffer::GetColorTexture() const
{
  return m_pColorTex;
}

const std::shared_ptr<Texture>& Framebuffer::GetDepthTexture() const
{
  return m_pDepthTex;
}

void Framebuffer::Bind() const
{
  glBindFramebuffer(GL_FRAMEBUFFER, m_uBufferId);
}

void Framebuffer::BindScreen()
{
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
