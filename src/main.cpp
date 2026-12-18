#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "Shaders.h"
#include "Model.h"
#include "Texture.h"

// Sets up the initial scene, including loading models and textures.
void configScene();

// Renders the whole scene on every frame.
void renderScene();

// Sets up the scene lights.
void setLights();

// Draws an object using a given material and a transformation matrix.
void drawObjectMat(Model model, Material material, glm::mat4 M, bool renderFillMode);

// Draws an object using given textures and a transformation matrix.
void drawObjectTex(Model model, Textures textures, glm::mat4 M, bool renderFillMode);

// Checks for a collision between two positions in space (the rocket and an obstacle).
bool checkCollision(const glm::vec3 &pos1, const glm::vec3 &pos2);

// Draws the obstacles in the scene.
void drawObstacles();

// Draws the rocket in the scene.
void drawRocket();

// Draws the platform in the scene.
void drawPlatform();

// Randomizes the position of the obstacles along the X axis.
void randomizeObstacles();

// Animates the rocket take-off.
void rocketTakeOffAnimation();

// Animates the rocket landing.
void rocketLandingAnimation();

// Animates the rocket moving to the left.
void rocketTurnLeftAnimation();

// Animates the rocket moving to the right.
void rocketTurnRightAnimation();

// Checks whether there is any pending movement to perform.
void checkMovement();

// Turns off the spotlights given in the array.
void turnOffSpotlight(const std::vector<int> &spotlightIndexes);

// Turns on the spotlights given in the array.
void turnOnSpotlight(const std::vector<int> &spotlightIndexes);

// Callback that handles framebuffer size changes.
void framebufferSizeCallback(GLFWwindow *window, int width, int height);

// Callback that handles keyboard events.
void keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods);

// Callback that handles mouse scroll events.
void scrollCallback(GLFWwindow *window, double xoffset, double yoffset);

// Callback that handles mouse cursor movement events.
void cursorPosCallback(GLFWwindow *window, double xpos, double ypos);

// Shaders

Shaders shaders;

// Image textures

Texture imgNoEmissive;
Texture wallDiffuse;
Texture wallSpecular;
Texture wallNormal;
Texture groundDiffuse;
Texture groundSpecular;
Texture groundNormal;
Texture groundEmissive;
Texture skyDiffuse;
Texture obstacleDiffuse;
Texture obstacleSpecular;
Texture obstacleEmissive;
Texture obstacleNormal;
Texture platformDiffuse;
Texture platformSpecular;
Texture platformEmissive;
Texture platformNormal;

// Models

Model sphere;
Model rocketNose;
Model rocketNoseScrews;
Model rocketBody;
Model rocketBodyScrews;
Model rocketBack;
Model rocketFins;
Model rocketFlare;
Model sky;
Model ground;
Model walls;
Model platform;
Model spotlight;
Model obstacle;

// Lights

#define NLD 1
#define NLP 0
#define NLS 3
Light lightG;
Light lightD[NLD];
Light lightP[NLP];
Light lightS[NLS];
float globalLightIntensity = 0.5;
float directionalLightIntensity = 0.5;
bool isSpotlightOn[3] = {true, true, true};

// Materials

Material mLight;
Material mSilver;
Material mRuby;
Material mChrome;
Material mFlare;

// Textures

Textures texRocket;
Textures texWall;
Textures texSky;
Textures texGround;
Textures texPlatform;
Textures texObstacle;

// Viewport

int w = 1280;
int h = 720;

// Camera

glm::mat4 P;
glm::mat4 V;
constexpr float nplane = 0.1;
constexpr float fplane = 200.0;

// Camera movement

int cameraMode = 0;
constexpr float minFovy = 10.0;
constexpr float maxFovy = 100.0;
float fovy = 80.0;
float alphaX = 0.0;
float alphaY = 45.0;
constexpr float alphaYMax = 89.0;
constexpr float alphaYMin = 0.0;
float lastX = -1.0f;
float lastY = -1.0f;

// Obstacles

constexpr short numObstacles = 30;
float obstaclesGlobalRotation = 0.0;
constexpr float obstaclesInitialYPos = 43.0;
float obstaclesYPos = 43.0;
constexpr float obstaclesFinalYPos = 48.0;
float obstaclesXPos[numObstacles];

// Ground

constexpr float groundYPos = 46.0;
float groundGlobalRotation = 0.0;

// Platform

constexpr float platformShowYPos = groundYPos + 1.0;
constexpr float platformHideYPos = groundYPos - 1.0;
float platformYPos = platformShowYPos;

// Rocket

constexpr float rocketHeight = 2.2;
constexpr float rocketLandedYPos = platformShowYPos;
constexpr float rocketFlyingHeight = rocketLandedYPos + rocketHeight / 2;
double rocketXPos = 0.0;
int rocketLane = 0;
float rocketYPos = rocketLandedYPos;
float rocketNoseAngle = 0.0;
glm::vec3 rocketPos;
float rocketAngle = 0.0;

// Animations

float animationSteps = 30.0;
bool isRocketTakingOff = false;
bool isRocketLanding = false;
bool isRocketTurningLeft = false;
bool isRocketTurningRight = false;
bool isRocketFlying = false;
constexpr float maxRotationSpeed = 1.0;
constexpr float minRotationSpeed = 0.05;
float rotationSpeed = 0.05;
float globalXRotation = 0.0;

// Modes
bool isMouseMode = false;

bool isRocketFillMode = true;
bool isObstacleFillMode = true;
bool isPlatformFillMode = true;
bool isSkyFillMode = true;
bool isGroundFillMode = true;
bool isWallFillMode = true;
bool isSpotlightsFillMode = true;

int main()
{

   // Initialize GLFW
   if (!glfwInit())
      return -1;
   glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
   glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
   glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
   glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

   // Create the window
   GLFWwindow *window;
   window = glfwCreateWindow(w, h, "Rocket Game", NULL, NULL);
   if (!window)
   {
      glfwTerminate();
      return -1;
   }
   glfwMakeContextCurrent(window);
   glfwSwapInterval(1);

   // Initialize GLEW
   glewExperimental = GL_TRUE;
   GLenum err = glewInit();
   if (GLEW_OK != err)
   {
      std::cout << "Error: " << glewGetErrorString(err) << std::endl;
      return -1;
   }
   std::cout << "Status: Using GLEW " << glewGetString(GLEW_VERSION) << std::endl;
   const GLubyte *oglVersion = glGetString(GL_VERSION);
   std::cout << "This system supports OpenGL Version: " << oglVersion << std::endl;

   // Set up the callbacks
   glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
   glfwSetKeyCallback(window, keyCallback);
   glfwSetScrollCallback(window, scrollCallback);
   glfwSetCursorPosCallback(window, cursorPosCallback);

   configScene();
   while (!glfwWindowShouldClose(window))
   {
         renderScene();
         glfwSwapBuffers(window);
         glfwPollEvents();
   }
   glfwDestroyWindow(window);
   glfwTerminate();

   return 0;
}

void configScene()
{
   // Depth test
   glEnable(GL_DEPTH_TEST);

   // Transparency
   glEnable(GL_BLEND);
   glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

   // Initialize shaders
   shaders.initShaders("resources/shaders/vshader.glsl", "resources/shaders/fshader.glsl");

   // Initialize models
   rocketNose.initModel("resources/models/rocket/rocket_nose.obj");
   rocketBody.initModel("resources/models/rocket/rocket_body.obj");
   rocketNoseScrews.initModel("resources/models/rocket/rocket_nose_screws.obj");
   rocketBodyScrews.initModel("resources/models/rocket/rocket_body_screws.obj");
   rocketBack.initModel("resources/models/rocket/rocket_back.obj");
   rocketFins.initModel("resources/models/rocket/rocket_fins.obj");
   rocketFlare.initModel("resources/models/rocket/rocket_flare.obj");
   platform.initModel("resources/models/platform.obj");
   spotlight.initModel("resources/models/cylinder.obj");

   sphere.initModel("resources/models/sphere.obj");
   sky.initModel("resources/models/outer.obj");
   ground.initModel("resources/models/inner.obj");
   walls.initModel("resources/models/walls.obj");
   obstacle.initModel("resources/models/rock.obj");

   // Initialize images
   imgNoEmissive.initTexture("resources/textures/no_emissive.png");
   wallDiffuse.initTexture("resources/textures/walls/rock_diffuse.jpg");
   wallSpecular.initTexture("resources/textures/walls/rock_specular.jpg");
   wallNormal.initTexture("resources/textures/walls/rock_normal.jpg");
   groundDiffuse.initTexture("resources/textures/ground/lava_diffuse.jpg");
   groundSpecular.initTexture("resources/textures/ground/lava_specular.jpg");
   groundEmissive.initTexture("resources/textures/ground/lava_emissive.jpg");
   groundNormal.initTexture("resources/textures/ground/lava_normal.jpg");
   skyDiffuse.initTexture("resources/textures/sky/nightsky.jpg");
   obstacleDiffuse.initTexture("resources/textures/obstacle/magma_diffuse.jpg");
   obstacleSpecular.initTexture("resources/textures/obstacle/magma_specular.jpg");
   obstacleEmissive.initTexture("resources/textures/obstacle/magma_emissive.jpg");
   obstacleNormal.initTexture("resources/textures/obstacle/magma_normal.jpg");
   platformDiffuse.initTexture("resources/textures/platform/platform_diffuse.jpg");
   platformSpecular.initTexture("resources/textures/platform/platform_specular.jpeg");
   platformEmissive.initTexture("resources/textures/platform/platform_emissive.jpg");
   platformNormal.initTexture("resources/textures/platform/platform_normal.jpg");

   // Lights
   lightD[0].direction = glm::vec3(0.0, 0.0, 1.0);

   for (auto &i : lightS)
   {
      i.innerCutOff = 1.0;
      i.outerCutOff = lightS[0].innerCutOff + 5.0f;
      i.ambient = glm::vec3(0.5);
      i.diffuse = glm::vec3(0.9);
      i.specular = glm::vec3(0.9);
      i.c0 = 1.000;
      i.c1 = 0.090;
      i.c2 = 0.032;
   }

   // Materials
   mLight.ambient = glm::vec4(0.0, 0.0, 0.0, 1.0);
   mLight.diffuse = glm::vec4(0.0, 0.0, 0.0, 1.0);
   mLight.specular = glm::vec4(0.0, 0.0, 0.0, 1.0);
   mLight.emissive = glm::vec4(1.0, 1.0, 1.0, 1.0);
   mLight.shininess = 1.0;

   mSilver.ambient = glm::vec4{0.23125f, 0.23125f, 0.23125f, 1.0f};
   mSilver.diffuse = glm::vec4{0.2775f, 0.2775f, 0.2775f, 1.0f};
   mSilver.specular = glm::vec4{0.773911f, 0.773911f, 0.773911f, 1.0f};
   mSilver.emissive = glm::vec4{0, 0, 0, 1.0f};
   mSilver.shininess = 100.0f;

   mRuby.ambient = glm::vec4{0.1745f, 0.01175f, 0.01175f, 0.55f};
   mRuby.diffuse = glm::vec4{0.61424f, 0.04136f, 0.04136f, 0.55f};
   mRuby.specular = glm::vec4{0.727811f, 0.626959f, 0.626959f, 0.55f};
   mRuby.emissive = glm::vec4{0, 0, 0, 1.0f};
   mRuby.shininess = 76.8f;

   mChrome.ambient = glm::vec4{0.05375f, 0.05f, 0.06625f, 0.82f};
   mChrome.diffuse = glm::vec4{0.18275f, 0.17f, 0.22525f, 1.0f};
   mChrome.specular = glm::vec4{0.332741f, 0.328634f, 0.346435f, 0.82f};
   mChrome.emissive = glm::vec4{0, 0, 0, 1.0f};
   mChrome.shininess = 38.4f;

   mFlare.ambient = glm::vec4{0.2125f, 0.1275f, 0.054f, 1.0f};
   mFlare.diffuse = glm::vec4{0.714f, 0.4284f, 0.18144f, 1.0f};
   mFlare.specular = glm::vec4{0.393548f, 0.271906f, 0.166721f, 1.0f};
   mFlare.emissive = glm::vec4{0.714f, 0.4284f, 0.18144f, 1.0f};
   mFlare.shininess = 25.6f;

   // Textures
   texWall.diffuse = wallDiffuse.getTexture();
   texWall.specular = wallSpecular.getTexture();
   texWall.emissive = imgNoEmissive.getTexture();
   texWall.normal = wallNormal.getTexture();
   texWall.shininess = 50.0;

   texSky.diffuse = skyDiffuse.getTexture();
   texSky.specular = skyDiffuse.getTexture();
   texSky.emissive = skyDiffuse.getTexture();
   texSky.normal = 0;
   texSky.shininess = 50.0;

   texGround.diffuse = groundDiffuse.getTexture();
   texGround.specular = groundSpecular.getTexture();
   texGround.emissive = groundEmissive.getTexture();
   texGround.normal = groundNormal.getTexture();
   texGround.shininess = 100.0;

   texObstacle.diffuse = obstacleDiffuse.getTexture();
   texObstacle.specular = obstacleSpecular.getTexture();
   texObstacle.emissive = obstacleEmissive.getTexture();
   texObstacle.normal = obstacleNormal.getTexture();
   texObstacle.shininess = 50.0;

   texPlatform.diffuse = platformDiffuse.getTexture();
   texPlatform.specular = platformSpecular.getTexture();
   texPlatform.emissive = platformEmissive.getTexture();
   texPlatform.normal = platformNormal.getTexture();
   texPlatform.shininess = 100.0;

   randomizeObstacles();
}

void renderScene()
{
   glClearColor(0.0, 0.0, 0.0, 0.0);
   glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

   shaders.useShaders();

   // P matrix
   float aspect = static_cast<float>(w) / static_cast<float>(h);

   // V matrix
   float x = 5.0f * glm::cos(glm::radians(alphaY)) * glm::sin(glm::radians(alphaX));
   float y = 5.0f * glm::sin(glm::radians(alphaY));
   float z = 5.0f * glm::cos(glm::radians(alphaY)) * glm::cos(glm::radians(alphaX));
   glm::vec3 eye;
   glm::vec3 center;

   switch (cameraMode)
   {
   case 0:
      P = glm::perspective(glm::radians(fovy), aspect, nplane, fplane);
      eye = glm::vec3(x + rocketXPos, y + rocketYPos, z);
      center = glm::vec3(rocketXPos, rocketYPos + rocketHeight / 2, 0.0);
      break;
   case 1:
      P = glm::perspective(glm::radians(60.0f), aspect, nplane, fplane);
      eye = glm::vec3(rocketXPos, isRocketFlying ? rocketYPos : rocketYPos + rocketHeight, isRocketFlying ? -rocketHeight : 0.0);
      center = glm::vec3(rocketXPos, rocketYPos, -10.0);
      break;
   case 2:
      P = glm::perspective(glm::radians(80.0f), aspect, nplane, fplane);
      eye = glm::vec3(0.0f, 52.0f, 3.0f);
      center = glm::vec3(0.0f, 48.5f, -2.5f);
      break;
   }

   shaders.setVec3("ueye", eye);

   glm::vec3 up(0.0f, 1.0f, 0.0f);

   V = glm::lookAt(eye, center, up);

   // Handle animations
   groundGlobalRotation += 0.005;
   if (isRocketFlying)
   {
      globalXRotation += rotationSpeed;
      obstaclesGlobalRotation += rotationSpeed;
   }
   checkMovement();

   // Build the scene
   setLights();
   glm::mat4 flyingRotation = glm::rotate(I, glm::radians(globalXRotation), glm::vec3(1.0, 0, 0.0));
   drawObjectTex(sky, texSky, flyingRotation * 0.1f, isSkyFillMode);

   glEnable(GL_CULL_FACE);
      drawObjectTex(walls, texWall, flyingRotation, isWallFillMode);
      glm::mat4 rotateGround = glm::rotate(I, glm::radians(globalXRotation + groundGlobalRotation), glm::vec3(1.0, 0, 0.0));
      drawObjectTex(ground, texGround, rotateGround, isGroundFillMode);
      drawObstacles();
   glDisable(GL_CULL_FACE);
   
   drawRocket();
   if (!isRocketFlying || isRocketLanding)
      drawPlatform();
   
}

void setLights()
{
   lightG.ambient = glm::vec3(globalLightIntensity);
   shaders.setLight("ulightG", lightG);

   lightD[0].ambient = glm::vec3(directionalLightIntensity);
   lightD[0].diffuse = glm::vec3(directionalLightIntensity);
   lightD[0].specular = glm::vec3(directionalLightIntensity);
   
   for (int i = 0; i < NLD; i++)
      shaders.setLight("ulightD[" + std::to_string(i) + "]", lightD[i]);

   for (int i = 0; i < NLS; i++)
   {
      glm::mat4 scaleSpotlight = glm::scale(I, glm::vec3(0.05, 0.1, 0.05));
      glm::mat4 translateZSpotlight = glm::translate(I, glm::vec3(0, 0, 0.5f));
      glm::mat4 rotateXSpotlight = glm::rotate(I, glm::radians(-15.0f), glm::vec3(1.0f, 0, 0));
      glm::mat4 rotateYSpotlight = glm::rotate(I, glm::radians(static_cast<float>(i * 120)), glm::vec3(0, 1.0, 0));
      glm::mat4 translateXYSpotlight = glm::translate(I, glm::vec3(rocketXPos, platformYPos - 0.05, 0));
      
      lightS[i].position = glm::vec3((translateXYSpotlight * rotateYSpotlight * translateZSpotlight)[3]);
      lightS[i].direction = glm::vec3(rocketXPos, platformYPos + rocketHeight, 0.0) - lightS[i].position;
      
      shaders.setLight("ulightS[" + std::to_string(i) + "]", lightS[i]);
      
      if (!isRocketFlying || isRocketLanding)
         drawObjectMat(spotlight, mSilver, translateXYSpotlight * rotateYSpotlight * rotateXSpotlight * translateZSpotlight * scaleSpotlight, isSpotlightsFillMode);

      if (isSpotlightOn[i] && (!isRocketFlying || isRocketLanding))
      {
         glm::mat4 scaleLight = glm::scale(I, glm::vec3(0.02, 0.02, 0.02));
         glm::mat4 translateZLight = glm::translate(I, glm::vec3(0, 0, 0.49f));
         glm::mat4 translateXYLight = glm::translate(I, glm::vec3(rocketXPos, platformYPos + 0.05, 0));
         drawObjectMat(sphere, mLight, translateXYLight * rotateYSpotlight * translateZLight * scaleLight, true);
      }
   }
}

void drawObjectMat(Model model, const Material material, const glm::mat4 M, bool renderFillMode)
{
   shaders.setMat4("uN", glm::transpose(glm::inverse(M)));
   shaders.setMat4("uM", M);
   shaders.setMat4("uPVM", P * V * M);
   shaders.setBool("uWithMaterials", true);
   shaders.setMaterial("umaterial", material);
   model.renderModel(renderFillMode ? GL_FILL : GL_LINE);
}

void drawObjectTex(Model model, const Textures textures, const glm::mat4 M, bool renderFillMode)
{
   shaders.setMat4("uN", glm::transpose(glm::inverse(M)));
   shaders.setMat4("uM", M);
   shaders.setMat4("uPVM", P * V * M);
   shaders.setBool("uWithMaterials", false);
   shaders.setTextures("utextures", textures);
   if (textures.normal != 0)
      shaders.setBool("uWithNormals", true);
   else
      shaders.setBool("uWithNormals", false);
   model.renderModel(renderFillMode ? GL_FILL : GL_LINE);
}

bool checkCollision(const glm::vec3 &pos1, const glm::vec3 &pos2)
{
   float distance = glm::distance(pos1, pos2);
   return distance < 2.7f;
}

void drawObstacles()
{
   for (int i = 1; i < numObstacles - 1; i++)
   {
      glm::mat4 translate = glm::translate(I, glm::vec3(obstaclesXPos[i], obstaclesYPos, 0));
      glm::mat4 rotate = glm::rotate(I, glm::radians(i * 360.0f / numObstacles + obstaclesGlobalRotation), glm::vec3(1.0, 0, 0.0));
      glm::mat4 obstacleTransform = rotate * translate;
      if (isRocketTakingOff || isRocketFlying || isRocketLanding)
         drawObjectTex(obstacle, texObstacle, obstacleTransform, isObstacleFillMode);
      glm::vec3 obstaclePos = glm::vec3(obstacleTransform[3]);
      if (checkCollision(rocketPos, obstaclePos))
      {
         turnOnSpotlight({0, 1, 2});
         rotationSpeed = 0.05;
         isRocketLanding = true;
      }
   }
}

void drawRocket()
{
   glm::mat4 rotate = glm::rotate(I, glm::radians(rocketAngle), glm::vec3(1.0, 0, 0.0));
   glm::mat4 translate = glm::translate(I, glm::vec3(rocketXPos, rocketYPos, 0.0));
   drawObjectMat(rocketBody, mSilver, translate * rotate, isRocketFillMode);

   drawObjectMat(rocketBodyScrews, mChrome, translate * rotate, isRocketFillMode);
   drawObjectMat(rocketBack, mChrome, translate * rotate, isRocketFillMode);
   drawObjectMat(rocketFins, mChrome, translate * rotate, isRocketFillMode);

   glm::mat4 rotateNose = glm::rotate(I, glm::radians(rocketNoseAngle), glm::vec3(0.0, 0, 1.0));
   glm::mat4 translateNose = glm::translate(I, glm::vec3(0.225, -2.04, 0.0));
   glm::mat4 translateNoseBack = glm::translate(I, glm::vec3(-0.225, 2.04, 0.0));
   drawObjectMat(rocketNoseScrews, mChrome, translate * rotate * translateNoseBack * rotateNose * translateNose, isRocketFillMode);
   glDepthMask(GL_FALSE);
   drawObjectMat(rocketNose, mRuby, translate * rotate * translateNoseBack * rotateNose * translateNose, isRocketFillMode);
   glDepthMask(GL_TRUE);

   if ((isRocketTakingOff || isRocketFlying) && !isRocketLanding)
   {
      glm::mat4 scale = glm::scale(I, glm::vec3(1.0, 1.0 + (rotationSpeed - minRotationSpeed) * 2.0, 1.0));
      glm::mat4 translateFlare = glm::translate(I, glm::vec3(rocketXPos, rocketYPos, (rotationSpeed - minRotationSpeed) * 0.5));
      drawObjectMat(rocketFlare, mFlare, translateFlare * rotate * scale, isRocketFillMode);
   }
   translate = glm::translate(I, glm::vec3(rocketXPos, rocketYPos, -(rocketHeight / 2)));
   rocketPos = glm::vec3((translate * rotate)[3]);
}

void drawPlatform()
{
   glm::mat4 translate = glm::translate(I, glm::vec3(rocketXPos, platformYPos, 0.0));
   drawObjectTex(platform, texPlatform, translate, isPlatformFillMode);
}

void randomizeObstacles()
{
   for (float &obstacleXPos : obstaclesXPos)
      obstacleXPos = 4.0 * ((rand() % 3) - 1);
}

void rocketTakeOffAnimation()
{
   rocketAngle = rocketAngle > -90.0f ? rocketAngle - (90.0f / animationSteps) : rocketAngle;
   rocketYPos = rocketYPos < rocketFlyingHeight ? rocketYPos + ((rocketFlyingHeight - rocketLandedYPos) / animationSteps) : rocketYPos;
   obstaclesYPos = obstaclesYPos < obstaclesFinalYPos ? obstaclesYPos + ((obstaclesFinalYPos - obstaclesInitialYPos) / animationSteps) : obstaclesYPos;
   platformYPos = platformYPos > platformHideYPos ? platformYPos - ((platformShowYPos - platformHideYPos) / animationSteps) : platformYPos;

   if (rocketAngle <= -90.0f && rocketYPos >= rocketFlyingHeight)
   {
      isRocketTakingOff = false;
      isRocketFlying = true;
   }
}

void rocketLandingAnimation()
{
   rocketAngle = rocketAngle < 0.0 ? rocketAngle + (90.0f / animationSteps) : rocketAngle;
   rocketYPos = rocketYPos > rocketLandedYPos ? rocketYPos - (rocketHeight / animationSteps) : rocketYPos;
   obstaclesYPos = obstaclesYPos > obstaclesInitialYPos ? obstaclesYPos - ((obstaclesFinalYPos - obstaclesInitialYPos) / animationSteps) : obstaclesYPos;
   platformYPos = platformYPos < platformShowYPos ? platformYPos + ((platformShowYPos - platformHideYPos) / animationSteps) : platformYPos;
   if (rocketAngle >= 0.0 && rocketYPos <= rocketLandedYPos)
   {
      isRocketLanding = false;
      isRocketFlying = false;
      obstaclesGlobalRotation = 0.0;
      randomizeObstacles();
   }
}

void rocketTurnLeftAnimation()
{
   rocketXPos = rocketXPos > 4.0 * rocketLane ? rocketXPos - 0.2 : rocketXPos;
   if (rocketXPos <= 4.0 * rocketLane)
   {
      rocketXPos = 4.0 * rocketLane;
      isRocketTurningLeft = false;
   }
}

void rocketTurnRightAnimation()
{
   rocketXPos = rocketXPos < 4.0 * rocketLane ? rocketXPos + 0.2 : rocketXPos;
   if (rocketXPos >= 4.0 * rocketLane)
   {
      rocketXPos = 4.0 * rocketLane;
      isRocketTurningRight = false;
   }
}

void checkMovement()
{
   if (isRocketTakingOff)
      rocketTakeOffAnimation();
   if (isRocketLanding)
      rocketLandingAnimation();
   if (isRocketTurningLeft)
      rocketTurnLeftAnimation();
   if (isRocketTurningRight)
      rocketTurnRightAnimation();
}

// Event Handlers
void framebufferSizeCallback(GLFWwindow *window, int width, int height)
{
   glViewport(0, 0, width, height);
   w = width;
   h = height;
}

void turnOffSpotlight(const std::vector<int> &spotlightIndexes)
{
   for (int i : spotlightIndexes)
   {
      lightS[i].ambient = glm::vec3(0.0);
      lightS[i].diffuse = glm::vec3(0.0);
      lightS[i].specular = glm::vec3(0.0);
   }
}

void turnOnSpotlight(const std::vector<int> &spotlightIndexes)
{
   for (int i : spotlightIndexes)
   {
      lightS[i].ambient = glm::vec3(0.5);
      lightS[i].diffuse = glm::vec3(0.9);
      lightS[i].specular = glm::vec3(0.9);
   }
}

void keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
   switch (key)
   {
   case GLFW_KEY_LEFT:
      if (action == GLFW_PRESS && rocketLane > -1 && isRocketFlying)
      {
         rocketLane--;
         isRocketTurningLeft = true;
      }
      break;
   case GLFW_KEY_RIGHT:
      if (action == GLFW_PRESS && rocketLane < 1 && isRocketFlying)
      {
         rocketLane++;
         isRocketTurningRight = true;
      }
      break;
   case GLFW_KEY_UP:
      if (action == GLFW_PRESS && rotationSpeed < maxRotationSpeed - 0.05)
         rotationSpeed += 0.05;
      break;
   case GLFW_KEY_DOWN:
      if (action == GLFW_PRESS && rotationSpeed > minRotationSpeed + 0.05)
         rotationSpeed -= 0.05;
      break;
   case GLFW_KEY_C:
      if (action == GLFW_PRESS)
         cameraMode = (cameraMode + 1) % 3;
      break;
   case GLFW_KEY_I:
      if (action == GLFW_PRESS)
      {
         if (action == GLFW_PRESS && !isRocketFlying)
         {
            turnOffSpotlight({0, 1, 2});
            rotationSpeed = minRotationSpeed;
            isRocketTakingOff = true;
         }
         else
         {
            turnOnSpotlight({0, 1, 2});
            rotationSpeed = minRotationSpeed;
            isRocketLanding = true;
         }
      }
      break;
   case GLFW_KEY_G:
      if (action == GLFW_PRESS)
      {
         if (!mods & GLFW_MOD_SHIFT)
            globalLightIntensity = globalLightIntensity > 0.1 ? globalLightIntensity - 0.1 : globalLightIntensity;
         else
            globalLightIntensity = globalLightIntensity < 0.9 ? globalLightIntensity + 0.1 : globalLightIntensity;
      }
      break;
   case GLFW_KEY_D:
      if (action == GLFW_PRESS)
      {
         if (!mods & GLFW_MOD_SHIFT)
            directionalLightIntensity = directionalLightIntensity > 0.1 ? directionalLightIntensity - 0.1 : directionalLightIntensity;
         else
            directionalLightIntensity = directionalLightIntensity < 0.9 ? directionalLightIntensity + 0.1 : directionalLightIntensity;
      }
      break;
   case GLFW_KEY_F1:
      if (action == GLFW_PRESS && !isRocketFlying)
      {
         if (isSpotlightOn[0])
            turnOffSpotlight({0});
         else
            turnOnSpotlight({0});
         isSpotlightOn[0] = !isSpotlightOn[0];
      }
      break;
   case GLFW_KEY_F2:
      if (action == GLFW_PRESS && !isRocketFlying)
      {
         if (isSpotlightOn[1])
            turnOffSpotlight({1});
         else
            turnOnSpotlight({1});
         isSpotlightOn[1] = !isSpotlightOn[1];
      }
      break;
   case GLFW_KEY_F3:
      if (action == GLFW_PRESS && !isRocketFlying)
      {
         if (isSpotlightOn[2])
            turnOffSpotlight({2});
         else
            turnOnSpotlight({2});
         isSpotlightOn[2] = !isSpotlightOn[2];
      }
      break;
   case GLFW_KEY_N:
      if (!mods & GLFW_MOD_SHIFT)
         rocketNoseAngle = rocketNoseAngle < 90.0 ? rocketNoseAngle + 1.0 : rocketNoseAngle;
      else
         rocketNoseAngle = rocketNoseAngle > 0.0 ? rocketNoseAngle - 1.0 : rocketNoseAngle;
      break;
   case GLFW_KEY_M:
      if (action == GLFW_PRESS && cameraMode == 2)
         isMouseMode = !isMouseMode;
      break;
   case GLFW_KEY_1:
      if (action == GLFW_PRESS)
         isRocketFillMode = !isRocketFillMode;
      break;
   case GLFW_KEY_2:
      if (action == GLFW_PRESS)
         isObstacleFillMode = !isObstacleFillMode;
      break;
   case GLFW_KEY_3:
      if (action == GLFW_PRESS)
         isPlatformFillMode = !isPlatformFillMode;
      break;
   case GLFW_KEY_4:
      if (action == GLFW_PRESS)
         isSkyFillMode = !isSkyFillMode;
      break;
   case GLFW_KEY_5:
      if (action == GLFW_PRESS)
         isGroundFillMode = !isGroundFillMode;
      break;
   case GLFW_KEY_6:
      if (action == GLFW_PRESS)
         isWallFillMode = !isWallFillMode;
      break;
   case GLFW_KEY_7:
      if (action == GLFW_PRESS)
         isSpotlightsFillMode = !isSpotlightsFillMode;
      break;
   case GLFW_KEY_ESCAPE:
      glfwSetWindowShouldClose(window, GL_TRUE);
      break;
   }
}

void scrollCallback(GLFWwindow *window, double xoffset, double yoffset)
{
   if (cameraMode == 0)
   {
      if (yoffset > 0)
         fovy -= fovy > minFovy ? 5.0f : 0.0f;
      if (yoffset < 0)
         fovy += fovy < maxFovy ? 5.0f : 0.0f;
   }
   else if (cameraMode == 2 && isRocketFlying && isMouseMode)
   {
      if (yoffset > 0)
         rotationSpeed += rotationSpeed < maxRotationSpeed ? 0.05f : 0.0f;
      if (yoffset < 0)
         rotationSpeed -= rotationSpeed > 0.1 ? 0.05f : 0.0f;
   }
}

void cursorPosCallback(GLFWwindow *window, double xpos, double ypos)
{
   if (cameraMode == 0)
   {
      if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE)
      {
         lastX = -1.0f;
         lastY = -1.0f;
         return;
      }

      if (lastX == -1.0 || lastY == -1.0)
      {
         lastX = xpos;
         lastY = ypos;
         return;
      }

      double deltaX = xpos - lastX;
      double deltaY = ypos - lastY;

      float sensitivity = 180.0f;
      alphaX += sensitivity * -deltaX / (float)w;
      alphaY += sensitivity * deltaY / (float)h;

      alphaY = alphaY < alphaYMin ? alphaYMin : alphaY;
      alphaY = alphaY > alphaYMax ? alphaYMax : alphaY;

      lastX = xpos;
      lastY = ypos;
   }
   else if (cameraMode == 2 && isMouseMode)
   {
      if (isRocketFlying)
      {
         if (xpos >= 0 && xpos < (2 * w) / 5 && rocketLane != -1)
         {
            rocketLane = -1;
            rocketXPos = -4.0f;
         }
         else if (xpos >= (2 * w) / 5 && xpos < (3 * w) / 5 && rocketLane != 0)
         {
            rocketLane = 0;
            rocketXPos = 0;
         }
         else if (xpos >= (3 * w) / 5 && xpos < w && rocketLane != 1)
         {
            rocketLane = 1;
            rocketXPos = 4.0f;
         }
      }
   }
   else
      return;
}