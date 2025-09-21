/**
 *  @author David Gonzalez Ledesma
 **/

#pragma once
#include <cstdint>
#include <../glm/glm.hpp>

class Shader
{
private:
  static const uint32_t ERROR_SIZE = 256;
  uint32_t m_uId;
  int m_vPosLoc, m_vColorLoc, m_vTexCoordLoc, m_vNormalLoc;
  char m_sError[ERROR_SIZE];

public:
  Shader(const char* _sVertexCode, const char* _sFragmentCode);
  virtual ~Shader();

  /**
   * It returns the programId.
   */
  uint32_t GetId() const;
  /**
   * It returns the error log, if there was an error in the Shader constructor
   */
  const char* GetError() const;
  /**
   * It set the specific tasks in the program to OPENGL render pipeline.
   */
  void Use() const;
  /**
   * It indicates how to read the shader parameters in the Vertex class.
   */
  void SetupAttribs() const;
  /**
   * It returns the uniform variable Id in the program.  
   * @param _sName uniform variable name.
   * @return uniform variable Id. It will return -1, if it doesn't exist. 
   */
  int GetLocation(const char* _sName) const;

  /**
   * They set in the variable Id _iLoc the specified value.
   * @param _iLoc  uniform variable Id.
   * @param _iVal, _fVal, _vVec, _mMatrix values to set.
   */
  void SetInt(int _iLoc, int _iVal);
  void SetFloat(int _iLoc, float _fVal);
  void SetVec3(int _iLoc, const glm::vec3& _vVec);
  void SetVec4(int _iLoc, const glm::vec4& _vVec);
  void SetMatrix(int _iLoc, const glm::mat4& _mMatrix);
};