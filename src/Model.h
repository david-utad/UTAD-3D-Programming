/**
 *  @author David Gonzalez Ledesma
 **/

#pragma once
#include <memory>
#include "Entity.h"
#include "Mesh.h"

class Model : public Entity
{
private:
  const std::shared_ptr<Mesh> m_pMesh;

public:
  Model(const std::shared_ptr<Mesh>& _pMesh);

  virtual void Draw() override;
};