/**
 *  @author David Gonzalez Ledesma
 **/

#include "Buffer.h"
#include <./GL/glew.h>

Buffer::Buffer(std::vector<Vertex> _lVertex, std::vector<uint16_t> _lIndex)
{
  m_lVertextSize = static_cast<uint32_t>(_lIndex.size());
  glGenBuffers(1, &m_uValues);
  glGenBuffers(1, &m_uIndex);
  glBindBuffer(GL_ARRAY_BUFFER, m_uValues);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_uIndex);
  glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * _lVertex.size(), _lVertex.data(), GL_STATIC_DRAW);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(uint16_t) * m_lVertextSize, _lIndex.data(), GL_STATIC_DRAW);
}

Buffer::~Buffer()
{
  glDeleteBuffers(1, &m_uIndex);
  glDeleteBuffers(1, &m_uValues);
}

void Buffer::Draw(const Shader& _oShader) const
{
  glBindBuffer(GL_ARRAY_BUFFER, m_uValues);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_uIndex);
  _oShader.SetupAttribs();
  glDrawElements(GL_TRIANGLES, m_lVertextSize, GL_UNSIGNED_SHORT, nullptr);
}
