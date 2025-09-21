/**
 *  @author David Gonzalez Ledesma
 **/

#pragma once
#include <../glm/glm.hpp>
#include "Entity.h"
#include "Framebuffer.h"

class Camera : public Entity
{
private:
  glm::mat4 m_mProjection;
  glm::ivec4 m_vViewport;
  glm::vec3 m_vClearColor;
  std::shared_ptr<Framebuffer> m_pFramebuffer;

public:
  Camera();
  virtual ~Camera();

  const glm::mat4& GetProjection() const;
  const glm::ivec4& GetViewport() const;
  const glm::vec3& GetClearColor() const;
  const std::shared_ptr<Framebuffer> GetFramebuffer() const;

  void SetProjection(const glm::mat4& _mProjection);
  void SetViewport(const glm::ivec4& _vViewport);
  void SetClearColor(const glm::vec3& _vClearColor);
  void SetFramebuffer(const std::shared_ptr<Framebuffer>& _pFramebuffer);
  
  /**
   * It sets the projection, view and viewport to render the scene.
   */
  void Prepare();
};