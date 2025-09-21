/**
 *  @author David Gonzalez Ledesma
 **/

#include "Mesh.h"
#define TINYOBJLOADER_IMPLEMENTATION
#include <../tinyobjloader-master/tiny_obj_loader.h>
#include <stdexcept>
#include "State.h"
#include "Utils.h"

Mesh::Mesh()
{

}

Mesh::~Mesh()
{
  m_lBuffer.clear();
}

std::shared_ptr<Mesh> Mesh::Load(const char* _sFilename, const std::shared_ptr<Shader>& _pShader)
{
  std::shared_ptr<Mesh> pMesh = std::make_shared<Mesh>();
  tinyobj::ObjReaderConfig oReaderConfig;
  tinyobj::ObjReader oReader;
  oReaderConfig.mtl_search_path = Utils::ConcatPathToFile(_sFilename);
  if (oReader.ParseFromFile(_sFilename, oReaderConfig) && oReader.Error().empty())
  {
    tinyobj::attrib_t tAttrib = oReader.GetAttrib();
    std::vector<tinyobj::shape_t> vShapes = oReader.GetShapes();
    std::vector<tinyobj::material_t> vMaterials = oReader.GetMaterials();
    for (const tinyobj::shape_t& oShape : vShapes)
    {
      std::vector<Vertex> lVertex;
      std::vector<uint16_t> lIndex;
      for (const tinyobj::index_t& iIndex : oShape.mesh.indices)
      {
        glm::vec3 vPosition(tAttrib.vertices[3 * iIndex.vertex_index + 0], tAttrib.vertices[3 * iIndex.vertex_index + 1], tAttrib.vertices[3 * iIndex.vertex_index + 2]);
        glm::vec4 vColor(tAttrib.colors[3 * iIndex.vertex_index + 0], tAttrib.colors[3 * iIndex.vertex_index + 1], tAttrib.colors[3 * iIndex.vertex_index + 2], 1.f);
        glm::vec2 vTexCoord;
        if (iIndex.texcoord_index >= 0)
        {
          vTexCoord = glm::vec2(tAttrib.texcoords[2 * iIndex.texcoord_index + 0], 1 - tAttrib.texcoords[2 * iIndex.texcoord_index + 1]);
        }
        glm::vec3 vNormal;
        if (iIndex.normal_index >= 0)
        {
          vNormal = glm::vec3(tAttrib.normals[3 * iIndex.normal_index + 0], tAttrib.normals[3 * iIndex.normal_index + 1], tAttrib.normals[3 * iIndex.normal_index + 2]);
        }
        lVertex.push_back(Vertex(vPosition, vColor, vTexCoord, vNormal));
        lIndex.push_back(static_cast<uint16_t>(lIndex.size()));
      }
      tinyobj::material_t tMaterial = vMaterials[oShape.mesh.material_ids[0]];
      std::string sTexture(oReaderConfig.mtl_search_path + tMaterial.ambient_texname);
      if (!tMaterial.diffuse_texname.empty())
      {
        sTexture = oReaderConfig.mtl_search_path + tMaterial.diffuse_texname;
      }
      std::shared_ptr<Buffer> pBuffer = std::make_shared<Buffer>(lVertex, lIndex);
      std::shared_ptr<Texture> pTexture = Texture::Load(sTexture.c_str());
      Material oMaterial(pTexture, _pShader);
      oMaterial.SetColor(glm::vec4(tMaterial.diffuse[0], tMaterial.diffuse[1], tMaterial.diffuse[2], 1.f));
      oMaterial.SetShininess(static_cast<uint8_t>(tMaterial.shininess));
      pMesh->AddBuffer(pBuffer, oMaterial);
    }
  }
  return pMesh;
}

void Mesh::AddBuffer(const std::shared_ptr<Buffer>& _pBuffer, const Material& _oMaterial)
{
  m_lBuffer.push_back({ _pBuffer, _oMaterial });
}

size_t Mesh::GetNumBuffers() const
{
  return m_lBuffer.size();
}

const std::shared_ptr<Buffer> Mesh::GetBuffer(size_t _iIndex) const
{
  std::shared_ptr<Buffer> pBuffer = nullptr;
  if ((_iIndex >= 0) && (_iIndex < m_lBuffer.size()))
  {
    pBuffer = m_lBuffer[_iIndex].pBuffer;
  }
  return pBuffer;
}

std::shared_ptr<Buffer> Mesh::GetBuffer(size_t _iIndex)
{
  std::shared_ptr<Buffer> pBuffer = nullptr;
  if ((_iIndex >= 0) && (_iIndex < m_lBuffer.size()))
  {
    pBuffer = m_lBuffer[_iIndex].pBuffer;
  }
  return pBuffer;
}

const Material* Mesh::GetMaterial(size_t _iIndex) const
{
  const Material* pMaterial = nullptr;
  if ((_iIndex >= 0) && (_iIndex < m_lBuffer.size()))
  {
    pMaterial = &m_lBuffer[_iIndex].oMaterial;
  }
  return pMaterial;
}

Material* Mesh::GetMaterial(size_t _iIndex)
{
  Material* pMaterial = nullptr;
  if ((_iIndex >= 0) && (_iIndex < m_lBuffer.size()))
  {
    pMaterial = &m_lBuffer[_iIndex].oMaterial;
  }
  return pMaterial;
}

void Mesh::Draw()
{
  for (TBuffer oBuffer : m_lBuffer)
  {
    oBuffer.oMaterial.Prepare();
    oBuffer.pBuffer->Draw(*oBuffer.oMaterial.GetShader().get());
  }
}