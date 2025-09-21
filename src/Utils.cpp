/**
 *  @author David Gonzalez Ledesma
 **/

#include "Utils.h"
#include <./GL/glew.h>
#include <fstream>
#include <sstream>
#include "Shader.h"
#include "State.h"

bool Utils::SetupEnvironment()
{
  bool bRet = false;
  if (glewInit() == GLEW_OK)
  {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_SCISSOR_TEST);
    glEnable(GL_BLEND);

    // Load vertex and fragment shaders
    std::string sVertexCode = ReadFile("./data/shaders/vertex.glsl");
    std::string sFragmentCode = ReadFile("./data/shaders/fragment.glsl");
    State::m_pDefaultShader = std::make_shared<Shader>(sVertexCode.c_str(), sFragmentCode.c_str());

    bRet = true;
  }
  return bRet;
}

std::string Utils::ReadFile(const char* _sFilename)
{
  std::ifstream iStream(_sFilename, std::ios_base::binary);
  std::stringstream sStream;
  sStream << iStream.rdbuf();
  return sStream.str();
}

std::string Utils::ConcatPathToFile(const char* _sExtractPath, const char* _sFilename)
{
  std::string sRet("");
  if ((_sExtractPath != nullptr) && (strcmp(_sExtractPath, "") != 0))
  {
    int iFullLen = static_cast<int>(strlen(_sExtractPath));
    int iFileLen = 0;
    const char* pFin = _sExtractPath + (iFullLen - 1);
    while ((_sExtractPath < pFin) && (*pFin != '/'))
    {
      iFileLen++;
      pFin--;
    }
    // If pIni == pFin, there isn't any path because there isn't any '/' in _sExtractPath
    int iPathLen = (_sExtractPath < pFin) ? iFullLen - iFileLen : 0;
    sRet = std::string(_sExtractPath, iPathLen);
  }
  int iNameLen = (_sFilename != nullptr) ? static_cast<int>(strlen(_sFilename)) : 0;
  sRet += std::string(_sFilename, iNameLen);
  return sRet;
}