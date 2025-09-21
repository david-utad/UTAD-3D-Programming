/**
 *  @author David Gonzalez Ledesma
 **/

#include "Texture.h"
#include <./GL/glew.h>
#define STB_IMAGE_IMPLEMENTATION
#include <../stb_image.h>

Texture::Texture(uint32_t _uTextureId, glm::ivec2 _vSize) : m_uTextureId(_uTextureId), m_vSize(_vSize), m_bIsDepth(false)
{

}

Texture::Texture(uint16_t _uWidth, uint16_t _uHeight, bool _bIsDepth) : m_bIsDepth(_bIsDepth)
{
  glGenTextures(1, &m_uTextureId);
  glBindTexture(GL_TEXTURE_2D, m_uTextureId);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
  if (m_bIsDepth)
  {
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, _uWidth, _uHeight, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
  }
  else
  {
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, _uWidth, _uHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
  }
  glBindTexture(GL_TEXTURE_2D, 0);
}

Texture::~Texture()
{
  glBindTexture(GL_TEXTURE_2D, 0);
  glDeleteTextures(1, &m_uTextureId);
  m_uTextureId = 0;
  m_vSize = glm::ivec2();
}

std::shared_ptr<Texture> Texture::Load(const char* _sFilename)
{
  std::shared_ptr<Texture> pTexture = nullptr;
  glm::ivec2 vSize;
  uint8_t* sBuffer = stbi_load(_sFilename, &vSize.x, &vSize.y, nullptr, 4);
  if (sBuffer != nullptr)
  {
    uint32_t uTextureId = 0;
    glGenTextures(1, &uTextureId);
    glBindTexture(GL_TEXTURE_2D, uTextureId);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, vSize.x, vSize.y, 0, GL_RGBA, GL_UNSIGNED_BYTE, sBuffer);
    glGenerateMipmap(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, 0);
    stbi_image_free(sBuffer);
    pTexture = std::make_shared<Texture>(uTextureId, vSize);
  }
  return pTexture;
}

uint32_t Texture::GetId() const
{
  return m_uTextureId;
}

const glm::ivec2& Texture::GetSize() const
{
  return m_vSize;
}

bool Texture::IsDepth() const
{
  return m_bIsDepth;
}

void Texture::Bind() const
{
  glBindTexture(GL_TEXTURE_2D, m_uTextureId);
}
