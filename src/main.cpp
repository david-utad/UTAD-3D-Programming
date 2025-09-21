/**
 *  @author David Gonzalez Ledesma
 **/

#ifdef _MSC_VER
#pragma comment(linker, "/SUBSYSTEM:windows /ENTRY:mainCRTStartup")
#endif

#include <../glfw/glfw3.h>
#include <../glm/gtc/matrix_transform.hpp>
#include <vector>
#include "Utils.h"
#include "Vertex.h"
#include "Mesh.h"
#include "Camera.h"
#include "Model.h"
#include "World.h"

constexpr unsigned int WINDOW_WIDTH = 800;
constexpr unsigned int WINDOW_HEIGHT = 600;
constexpr float XSTEEPLIGHT = 0.25f;
constexpr float XCAMERAINC = 10.f;
constexpr float YCAMERAINC = 10.f;
constexpr float ZCAMERAINC = 10.f;
glm::vec3 vCameraInc(0.f, 0.f, 0.f);
glm::vec3 vLightPosition(-1.f, -1.f, -1.f);
bool bLightGoesLeft = true;

static void KeyCallback(GLFWwindow* _GLWndow, int _iKey, int _iScancode, int _iAction, int _iMods)
{
  if ((_GLWndow == glfwGetCurrentContext()))
  {
    switch (_iKey)
    {
    case GLFW_KEY_LEFT:
    { // Camera goes to the left
      if ((_iAction == GLFW_PRESS) || (_iAction == GLFW_REPEAT))
      {
        vCameraInc.x = -XCAMERAINC;
      }
      else if (_iAction == GLFW_RELEASE)
      {
        vCameraInc.x = 0.f;
      }
    }
    break;
    case GLFW_KEY_RIGHT:
    { // Camera goes to the right
      if ((_iAction == GLFW_PRESS) || (_iAction == GLFW_REPEAT))
      {
        vCameraInc.x = XCAMERAINC;
      }
      else if (_iAction == GLFW_RELEASE)
      {
        vCameraInc.x = 0.f;
      }
    }
    break;
    case GLFW_KEY_UP:
    { // Camera zoom in
      if ((_iAction == GLFW_PRESS) || (_iAction == GLFW_REPEAT))
      {
        vCameraInc.z = -ZCAMERAINC;
      }
      else if (_iAction == GLFW_RELEASE)
      {
        vCameraInc.z = 0.f;
      }
    }
    break;
    case GLFW_KEY_DOWN:
    { // Camera zoom out
      if ((_iAction == GLFW_PRESS) || (_iAction == GLFW_REPEAT))
      {
        vCameraInc.z = +ZCAMERAINC;
      }
      else if (_iAction == GLFW_RELEASE)
      {
        vCameraInc.z = 0.f;
      }
    }
    break;
    case GLFW_KEY_E:
    { // Camera up movement
      if ((_iAction == GLFW_PRESS) || (_iAction == GLFW_REPEAT))
      {
        vCameraInc.y = +YCAMERAINC;
      }
      else if (_iAction == GLFW_RELEASE)
      {
        vCameraInc.y = 0.f;
      }
    }
    break;
    case GLFW_KEY_Q:
    { // Camera down movement
      if ((_iAction == GLFW_PRESS) || (_iAction == GLFW_REPEAT))
      {
        vCameraInc.y = -YCAMERAINC;
      }
      else if (_iAction == GLFW_RELEASE)
      {
        vCameraInc.y = 0.f;
      }
    }
    break;
    default:
      break;
    }
  }
}

// The directional light only changes en X axis from -1 to 1 and returns.
static void XLightPosition(float _fDeltaTime)
{
  if (bLightGoesLeft)
  {
    vLightPosition.x += XSTEEPLIGHT * _fDeltaTime;
    if (vLightPosition.x >= 1.f)
    {
      vLightPosition.x = 1.f;
      bLightGoesLeft = false;
    }
  }
  else
  {
    vLightPosition.x -= XSTEEPLIGHT * _fDeltaTime;
    if (vLightPosition.x <= -1.f)
    {
      vLightPosition.x = -1.f;
      bLightGoesLeft = true;
    }
  }
}

int main() {
  // GFW Init
  if (glfwInit() == GLFW_TRUE)
  {
    // Create window
    glfwWindowHint(GLFW_RESIZABLE, false);
    glfwWindowHint(GLFW_SAMPLES, 8);
    GLFWwindow* GLMainWindow = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "DGL", nullptr, nullptr);
    if (GLMainWindow != nullptr)
    {
      // Set Window Context
      glfwMakeContextCurrent(GLMainWindow);
      glfwSetKeyCallback(GLMainWindow, &KeyCallback);
      if (Utils::SetupEnvironment())
      {
        // Variables for the logic
        double dLastTime = glfwGetTime();
        // Camera
        std::shared_ptr<Camera> pCamera = std::make_shared<Camera>();
        pCamera->SetClearColor(glm::vec3(0.02f, 0.08f, 0.35f)); // Clear backbuffer - Blue color
        pCamera->SetViewport(glm::ivec4(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT));
        pCamera->SetProjection(glm::perspective(glm::radians(45.f), (1.f * WINDOW_WIDTH) / WINDOW_HEIGHT, 0.1f, 100.f));
        pCamera->SetPosition(glm::vec3(0.f, 0.f, 65.f));
        // Mesh Gunslinger
        std::shared_ptr<Mesh> pMeshGunslinger = Mesh::Load("./data/Models/gunslinger.obj");
        // Mesh Wall
        glm::vec4 vColor(1.f, 1.f, 1.f, 1.f);
        glm::vec3 vNormal(0.f, 0.f, 1.f);
        std::vector<Vertex> lVertex = {
          Vertex(glm::vec3(-30.f, 30.f, 0.f), vColor, glm::ivec2(0, 0), vNormal),
          Vertex(glm::vec3(30.f, 30.f, 0.f), vColor, glm::ivec2(1, 0), vNormal),
          Vertex(glm::vec3(30.f, -30.f, 0.f), vColor, glm::ivec2(1, 1), vNormal),
          Vertex(glm::vec3(-30.f, -30.f, 0.f), vColor, glm::ivec2(0, 1), vNormal)
        };
        std::vector<uint16_t> lIndex = { 0, 1, 2, 2, 3, 0 };
        std::shared_ptr<Buffer> pBuffer = std::make_shared<Buffer>(lVertex, lIndex);
        Material oMaterialWall;
        std::shared_ptr<Mesh> pMeshWall = std::make_shared<Mesh>();
        pMeshWall->AddBuffer(pBuffer, oMaterialWall);
        // World
        World oWorld(glm::vec3(0.2f, 0.2f, 0.2f));
        oWorld.AddEntity(pCamera);
        std::shared_ptr <Light> oDirLight = std::make_shared<Light>(Light::ELightType::DIRECTIONAL);
        oDirLight->SetPosition(vLightPosition);
        oWorld.AddEntity(oDirLight);
        std::shared_ptr<Model> pModelGunslinger = std::make_shared<Model>(pMeshGunslinger);
        std::shared_ptr<Model> pModelWall = std::make_shared<Model>(pMeshWall);
        pModelWall->SetPosition(glm::vec3(0.f, 0.f, -10.f));
        oWorld.AddEntity(pModelGunslinger);
        oWorld.AddEntity(pModelWall);
        oWorld.SetShadows(true);
        oWorld.SetDepthOrtho(-70.f, 70.f, -70.f, 70.f, 1.f, 100.f);

        while ((!glfwWindowShouldClose(GLMainWindow)) && (!glfwGetKey(GLMainWindow, GLFW_KEY_ESCAPE)))
        {
          // Update dDeltaTime
          double dNow = glfwGetTime();
          float fDeltaTime = static_cast<float>(dNow - dLastTime);
          dLastTime = dNow;

          // Update the logic
          pCamera->SetPosition(pCamera->GetPosition() + (vCameraInc * fDeltaTime));
          XLightPosition(fDeltaTime);
          oDirLight->SetPosition(vLightPosition);
          oWorld.Update(fDeltaTime);

          // Render Scene
          oWorld.Draw();

          // Swap buffers
          glfwSwapBuffers(GLMainWindow);

          // Process events
          glfwPollEvents();
        }
      }
    }
    // Shutdown
    glfwTerminate();
  }
  return 0;
}