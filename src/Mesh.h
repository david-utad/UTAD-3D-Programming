/**
 *  @author David Gonzalez Ledesma
 **/

#pragma once
#include <memory>
#include <vector>
#include "Buffer.h"
#include "Material.h"

class Mesh
{
private:
  struct TBuffer
  {
    std::shared_ptr<Buffer> pBuffer;
    Material oMaterial;
  };
  std::vector<TBuffer> m_lBuffer;

public:
  Mesh();
  virtual ~Mesh();

  /**
   * It loads a mesh from a file name.
   * @param _sFilename url from the file system to load the mesh.
   * @param _pShader it will be used to render the mesh. If it is nullptr, it will be used the default shader.
   * @return the loaded mesh.
   */
  static std::shared_ptr<Mesh> Load(const char* _sFilename, const std::shared_ptr<Shader>& _pShader = nullptr);

  /**
   * It adds a new buffer to the mesh.
   * @param _pBuffer buffer to add.
   * @param _oMaterial specific material to draw the buffer.
   */
  void AddBuffer(const std::shared_ptr<Buffer>& _pBuffer, const Material& _oMaterial);
  /**
   * @return Number of buffers added to the mesh.
   */
  size_t GetNumBuffers() const;
  /**
   * They return the buffer added in the mesh with the specified index in the list.
   * @param _iIndex buffer index in the list
   * @return buffer allocated in the specified index.
   */
  const std::shared_ptr<Buffer> GetBuffer(size_t _iIndex) const;
  std::shared_ptr<Buffer> GetBuffer(size_t _iIndex);
  /**
   * They return the material added in the mesh with the specified index in the list.
   * @param _iIndex material index in the list
   * @return material allocated in the specified index.
   */
  const Material* GetMaterial(size_t _iIndex) const;
  Material* GetMaterial(size_t _iIndex);

  void Draw();
};