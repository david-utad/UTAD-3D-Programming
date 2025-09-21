/**
 *  @author David Gonzalez Ledesma
 **/

#pragma once
#include <../glm/glm.hpp>

class Vertex
{
public:
  glm::vec3 m_vPosition;
  glm::vec4 m_vColor;
  glm::vec2 m_vTexCoord;
  glm::vec3 m_vNormal;

  Vertex(glm::vec3 _vPosition, glm::vec4 _vColor, glm::vec2 _vTexCoord, glm::vec3 _vNormal);
  virtual ~Vertex();
};