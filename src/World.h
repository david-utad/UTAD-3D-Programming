/**
 *  @author David Gonzalez Ledesma
 **/

#pragma once
#include <../glm/glm.hpp>
#include <memory>
#include <vector>
#include "Entity.h"
#include "Camera.h"
#include "Light.h"

class World
{
private:
  std::vector<std::shared_ptr<Entity>> m_lEntity;
  std::vector<std::shared_ptr<Camera>> m_lCamera;
  std::vector<std::shared_ptr<Light>> m_lLight;
  glm::vec3 m_vAmbient;
  std::shared_ptr<Camera> m_pDepthCamera;
  std::shared_ptr<Shader> m_pShadowsShader, m_pDebugShader;
  bool m_bIsShadowEnabeld;

public:
  World(const glm::vec3& _vAmbient);
  virtual ~World();

  /**
   * It adds new entity to the world.
   * @param _pEntity new entity to add (camera is allowed too)
   */
  void AddEntity(const std::shared_ptr<Entity>& _pEntity);
  /**
   * It removes the entity from the world.
   * @param _pEntity entity to remove from the world (camera is allowed too)
   */
  void RemoveEntity(const std::shared_ptr<Entity>& _pEntity);

  /**
   * @return Number of entities (not cameras) added to the world.
   */
  size_t GetNumEntities() const;
  /**
   * They return the entity (not camera) added in the world with the specified index in the list.
   * @param _iIndex entity (not camera) index in the list
   * @return entity (not camera) allocated in the specified index.
   */
  const std::shared_ptr<Entity> GetEntity(size_t _iIndex) const;
  std::shared_ptr<Entity> GetEntity(size_t _iIndex);
  /**
   * It returns the ambient light in the world. 
  */
  const glm::vec3& GetAmbient() const;
  
  /**
   * It sets the ambient light in the world.
   * @param _vAmbient ambient light to set
  */
  void SetAmbient(const glm::vec3& _vAmbient);
  /**
   * It enables/disables the shadows in the scene.
   * @param _bEnable 
   */
  void SetShadows(bool _bEnable);
  /**
   * It creates a projection matrix for the depth camera.
   * @param _fLeft 
   * @param _fRight 
   * @param _fBottom
   * @param _fTop  
   * @param _fNear 
   * @param _fFar 
   */
  void SetDepthOrtho(float _fLeft, float _fRight, float _fBottom, float _fTop, float _fNear, float _fFar);

  /**
   * It updates all the entities in the world.
   * @param _fDeltaTime 
   */
  void Update(float _fDeltaTime);
  /**
   * It prepares all the cameras and draw all the entities in the world.
   */
  void Draw();
};