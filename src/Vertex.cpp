/**
 *  @author David Gonzalez Ledesma
 **/

#include "Vertex.h"

Vertex::Vertex(glm::vec3 _vPosition, glm::vec4 _vColor, glm::vec2 _vTexCoord, glm::vec3 _vNormal) :
  m_vPosition(_vPosition), m_vColor(_vColor), m_vTexCoord(_vTexCoord), m_vNormal(_vNormal)
{

}

Vertex::~Vertex()
{

}
