/**
 *  @author David Gonzalez Ledesma
 **/

#include "Camera.h"
#include <./GL/glew.h>
#include <../glm/gtc/matrix_transform.hpp>
#include "State.h"

Camera::Camera() : Entity(), m_mProjection(glm::mat4()), m_vViewport(glm::ivec4()), m_vClearColor(glm::vec3())
{
  m_pFramebuffer = nullptr;
}

Camera::~Camera()
{

}

const glm::mat4& Camera::GetProjection() const
{
  return m_mProjection;
}

const glm::ivec4& Camera::GetViewport() const
{
  return m_vViewport;
}

const glm::vec3& Camera::GetClearColor() const
{
  return m_vClearColor;
}

const std::shared_ptr<Framebuffer> Camera::GetFramebuffer() const
{
  return m_pFramebuffer;
}

void Camera::SetProjection(const glm::mat4& _mProjection)
{
  m_mProjection = _mProjection;
}

void Camera::SetViewport(const glm::ivec4& _vViewport)
{
  m_vViewport = _vViewport;
}

void Camera::SetClearColor(const glm::vec3& _vClearColor)
{
  m_vClearColor = _vClearColor;
}

void Camera::SetFramebuffer(const std::shared_ptr<Framebuffer>& _pFramebuffer)
{
  m_pFramebuffer = _pFramebuffer;
}

void Camera::Prepare()
{
  // Frame buffer
  if (m_pFramebuffer != nullptr)
  {
    m_pFramebuffer->Bind();
  }
  else
  {
    Framebuffer::BindScreen();
  }
  // Projection
  State::m_mProjection = m_mProjection;
  // View
  glm::vec3 vRot = GetRotation();
  glm::mat4 mYaw = glm::rotate(glm::mat4(1.f), -vRot.y, glm::vec3(0.f, 1.f, 0.f));
  glm::mat4 mPitch = glm::rotate(glm::mat4(1.f), -vRot.x, glm::vec3(1.f, 0.f, 0.f));
  glm::mat4 mRoll = glm::rotate(glm::mat4(1.f), -vRot.z, glm::vec3(0.f, 0.f, 1.f));
  State::m_mView = glm::translate(glm::mat4(1.f), -GetPosition()) * (mYaw * mPitch * mRoll);
  // Viewport and Scissor
  glViewport(m_vViewport[0], m_vViewport[1], m_vViewport[2], m_vViewport[3]);
  glScissor(m_vViewport[0], m_vViewport[1], m_vViewport[2], m_vViewport[3]);
  glClearColor(m_vClearColor.r, m_vClearColor.g, m_vClearColor.b, 1.f);
  glDepthMask(GL_TRUE);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
