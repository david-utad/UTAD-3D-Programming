/**
 *  @author David Gonzalez Ledesma
 **/

#pragma once
#include <vector>
#include <cstdint>
#include "Vertex.h"
#include "Shader.h"

class Buffer
{
private:
  uint32_t m_uIndex, m_uValues, m_lVertextSize;

public:
  Buffer(std::vector<Vertex> _lVertex, std::vector<uint16_t> _lIndex);
  ~Buffer();

  /**
   * It renders the buffer with the specific program associated.
   * @param _oShader program for rendering.
   */
  void Draw(const Shader& _oShader) const;
};

