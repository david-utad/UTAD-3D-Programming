/**
 *  @author David Gonzalez Ledesma
 **/

#include "State.h"

std::shared_ptr<Shader> State::m_pDefaultShader = nullptr;
glm::mat4 State::m_mProjection = glm::mat4();
glm::mat4 State::m_mView = glm::mat4();
glm::mat4 State::m_mModel = glm::mat4();
std::vector<std::shared_ptr<Light>> State::m_lLight;
glm::vec3 State::m_vAmbient = glm::vec3();
std::shared_ptr<Shader> State::m_pOverrideShader = nullptr;
glm::mat4 State::m_mDepthBias = glm::mat4();
bool State::m_bShadows = false;