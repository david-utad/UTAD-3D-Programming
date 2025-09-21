/**
 *  @author David Gonzalez Ledesma
 **/

#pragma once
#include <../glm/glm.hpp>
#include <memory>
#include <vector>
#include "Shader.h"
#include "LIght.h"

class State
{
public:
  static std::shared_ptr<Shader> m_pDefaultShader;
  static glm::mat4 m_mProjection;
  static glm::mat4 m_mView;
  static glm::mat4 m_mModel;
  static std::vector<std::shared_ptr<Light>> m_lLight;
  static glm::vec3 m_vAmbient;
  static std::shared_ptr<Shader> m_pOverrideShader;
  static glm::mat4 m_mDepthBias;
  static bool m_bShadows;
};