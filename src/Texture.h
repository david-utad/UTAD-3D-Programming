/**
 *  @author David Gonzalez Ledesma
 **/

#pragma once
#include <memory>
#include <cstdint>
#include <../glm/glm.hpp>

class Texture
{
private:
  uint32_t m_uTextureId;
  glm::ivec2 m_vSize;
  bool m_bIsDepth;

public:
  Texture(uint32_t _uTextureId, glm::ivec2 _vSize);
  Texture(uint16_t _uWidth, uint16_t _uHeight, bool _bIsDepth = false);
  virtual ~Texture();

  /**
   * It loads the texture with the specified file name.
   * @param _sFilename texture name in the file system.
   * @return The texture loaded. If it can't load the texture, it will return nullptr.
   */
  static std::shared_ptr<Texture> Load(const char* _sFilename);

  /**
   * It returns the texture Id. 
   */
  uint32_t GetId() const;
  /**
   * It returns the texture width and height.
   */
  const glm::ivec2& GetSize() const;
  /**
   * It returns true when the texture is generated for depth
   */
  bool IsDepth() const;

  /**
   * It prepares the texture for rendering.
   */
  void Bind() const;
};

