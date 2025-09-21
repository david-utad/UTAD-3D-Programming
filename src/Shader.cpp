/**
 *  @author David Gonzalez Ledesma
 **/

#include "Shader.h"
#include <./GL/glew.h>
#include <../glm/gtc/type_ptr.hpp>
#include "Vertex.h"

Shader::Shader(const char* _sVertexCode, const char* _sFragmentCode)
{
  m_uId = 0;
  m_vPosLoc = -1;
  m_vColorLoc = -1;
  m_vTexCoordLoc = -1;
  m_vNormalLoc = -1;
  m_sError[0] = '\0';
  int iRetCode;
  uint32_t uVertexId = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(uVertexId, 1, &_sVertexCode, nullptr);
  glCompileShader(uVertexId);
  glGetShaderiv(uVertexId, GL_COMPILE_STATUS, &iRetCode);
  if (iRetCode == GL_TRUE)
  {
    uint32_t uFragmentId = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(uFragmentId, 1, &_sFragmentCode, nullptr);
    glCompileShader(uFragmentId);
    glGetShaderiv(uFragmentId, GL_COMPILE_STATUS, &iRetCode);
    if (iRetCode == GL_TRUE)
    {
      m_uId = glCreateProgram();
      glAttachShader(m_uId, uVertexId);
      glAttachShader(m_uId, uFragmentId);
      glLinkProgram(m_uId);
      glGetProgramiv(m_uId, GL_LINK_STATUS, &iRetCode);
      if (iRetCode == GL_TRUE)
      {
        m_vPosLoc = glGetAttribLocation(m_uId, "vPos");
        m_vColorLoc = glGetAttribLocation(m_uId, "vColor");
        m_vTexCoordLoc = glGetAttribLocation(m_uId, "vTex");
        m_vNormalLoc = glGetAttribLocation(m_uId, "vNormal");
      }
      else
      {
        glGetProgramInfoLog(m_uId, ERROR_SIZE, nullptr, m_sError);
        glDeleteProgram(m_uId);
        m_uId = 0;
      }
    }
    else
    {
      glGetShaderInfoLog(uFragmentId, ERROR_SIZE, nullptr, m_sError);
    }
    glDeleteShader(uFragmentId);
  }
  else
  {
    glGetShaderInfoLog(uVertexId, ERROR_SIZE, nullptr, m_sError);
  }
  glDeleteShader(uVertexId);
}

Shader::~Shader()
{
  if (m_uId != 0)
  {
    glDeleteProgram(m_uId);
    m_uId = 0;
  }
  m_vPosLoc = -1;
  m_vColorLoc = -1;
  m_vTexCoordLoc = -1;
  m_vNormalLoc = -1;
  m_sError[0] = '\0';
}

uint32_t Shader::GetId() const
{
  return m_uId;
}

const char* Shader::GetError() const
{
  return m_sError;
}

void Shader::Use() const
{
  if (m_uId != 0)
  {
    glUseProgram(m_uId);
  }
}

void Shader::SetupAttribs() const
{
  if (m_vPosLoc != -1)
  {
    glEnableVertexAttribArray(m_vPosLoc);
    glVertexAttribPointer(m_vPosLoc, 3, GL_FLOAT, false, sizeof(Vertex), reinterpret_cast<const void*>(offsetof(Vertex, m_vPosition)));
  }
  if (m_vColorLoc != -1)
  {
    glEnableVertexAttribArray(m_vColorLoc);
    glVertexAttribPointer(m_vColorLoc, 3, GL_FLOAT, false, sizeof(Vertex), reinterpret_cast<const void*>(offsetof(Vertex, m_vColor)));
  }
  if (m_vTexCoordLoc != -1)
  {
    glEnableVertexAttribArray(m_vTexCoordLoc);
    glVertexAttribPointer(m_vTexCoordLoc, 3, GL_FLOAT, false, sizeof(Vertex), reinterpret_cast<const void*>(offsetof(Vertex, m_vTexCoord)));
  }
  if (m_vNormalLoc != -1)
  {
    glEnableVertexAttribArray(m_vNormalLoc);
    glVertexAttribPointer(m_vNormalLoc, 3, GL_FLOAT, false, sizeof(Vertex), reinterpret_cast<const void*>(offsetof(Vertex, m_vNormal)));
  }
}

int Shader::GetLocation(const char* _sName) const
{
  int iLoc = -1;
  if (m_uId != 0)
  {
    iLoc = glGetUniformLocation(m_uId, _sName);
  }
  return iLoc;
}

void Shader::SetInt(int _iLoc, int _iVal)
{
  if (_iLoc != -1)
  {
    glUniform1i(_iLoc, _iVal);
  }
}

void Shader::SetFloat(int _iLoc, float _fVal)
{
  if (_iLoc != -1)
  {
    glUniform1f(_iLoc, _fVal);
  }
}

void Shader::SetVec3(int _iLoc, const glm::vec3& _vVec)
{
  if (_iLoc != -1)
  {
    glUniform3f(_iLoc, _vVec[0], _vVec[1], _vVec[2]);
  }
}

void Shader::SetVec4(int _iLoc, const glm::vec4& _vVec)
{
  if (_iLoc != -1)
  {
    glUniform4f(_iLoc, _vVec[0], _vVec[1], _vVec[2], _vVec[3]);
  }
}

void Shader::SetMatrix(int _iLoc, const glm::mat4& _mMatrix)
{
  if (_iLoc != -1)
  {
    glUniformMatrix4fv(_iLoc, 1, GL_FALSE, glm::value_ptr(_mMatrix));
  }
}
