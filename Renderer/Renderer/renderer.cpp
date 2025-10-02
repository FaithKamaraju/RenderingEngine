
#include "renderer.h"
#include <iostream>
#include <memory>

#include "glad/glad.h"
#include "GLFW/glfw3.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "core/Constants.h"
#include "InputHandler.h"
#include "OpenGL/Shader.h"
#include "Window.h"
#include "core/Cameras/Camera.h"
#include "core/Lights/DirectionalLight.h"
#include "core/Lights/PointLight.h"
#include "core/Lights/SpotLight.h"
#include "core/Mesh/Model.h"
#include "core/MeshObjects/QuadMeshObject.h"


namespace RE {                                                                                                 

    Renderer* createRenderer()
    {
        return new Renderer();
    }

    int Renderer::mainLoop() {

        {
           
            std::shared_ptr<Window> window = std::make_shared<Window>(1280, 720, "Hello World!");

            window->initGLAD();
            window->setInputMode(GLFW_CURSOR, GLFW_CURSOR_DISABLED);
            glfwSwapInterval(1);

            InputHandler::GetInputHandlerInstance(window->getWindowRef());

            GLCall(glEnable(GL_DEPTH_TEST));
 /*           GLCall(glEnable(GL_CULL_FACE));
            GLCall(glCullFace(GL_BACK));*/


            QuadMeshObject quad{ 5.f, 5.f };
            quad.rotateLocal(glm::vec3(90.f, 0.f, 0.f));


            Shader shader;
            shader.AttachShaders("Resources/Shaders/BasicShader.glsl");
            shader.UseShaderProgram();

            GLCall(unsigned int MatricesBlockIndex = glGetUniformBlockIndex(shader.m_ShaderProgramID, "CameraData"));
            GLCall(glUniformBlockBinding(shader.m_ShaderProgramID, MatricesBlockIndex, BPI_GlobalCameraMatrices));

            GLCall(unsigned int DirLightBlockIndex = glGetUniformBlockIndex(shader.m_ShaderProgramID, "DirectionalLight"));
            GLCall(glUniformBlockBinding(shader.m_ShaderProgramID, DirLightBlockIndex, BPI_DirLight));

            GLCall(unsigned int LightsBlockIndex = glGetUniformBlockIndex(shader.m_ShaderProgramID, "Lights"));
            GLCall(glUniformBlockBinding(shader.m_ShaderProgramID, LightsBlockIndex, BPI_Lights));

            auto dirLight = std::make_shared<DirectionalLight>();
            dirLight->setPositionGlobal(4.0f, 4.0f, 4.0f);
            dirLight->direction = glm::normalize(glm::vec3(0.0f) - dirLight->transform.globalPosition);
            GLCall(glNamedBufferSubData(dirLight->DirLightUBO, 16, sizeof(glm::vec4), glm::value_ptr(dirLight->direction)));

            std::unique_ptr<Camera> camera = std::make_unique<Camera>(window, 60.0f);
            camera->translateGlobal(0.f, 0.f, 10.f);

            camera->beginPlay();
            dirLight->beginPlay();
            

            float deltaTime = 0.0f;	// Time between current frame and last frame
            float lastFrame = 0.0f; // Time of last frame

            GLCall(glClearColor(0.2f, 0.3f, 0.3f, 1.0f));
            /* Loop until the user closes the window */
            while (!window->getWindowShouldClose())
            {
                float currentFrame = (float)glfwGetTime();
                deltaTime = currentFrame - lastFrame;
                lastFrame = currentFrame;
                
                window->processInput();

                camera->processInput(deltaTime);
                camera->tick(deltaTime);  

                /* Render here */

                GLCall(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));
                
                quad.rotateGlobal(glm::vec3(10.f * deltaTime, 0.f, 0.f));

                shader.UseShaderProgram();
                shader.setMatrix4fv("model", 1, false, glm::value_ptr(quad.getModelMT()));
                shader.setMatrix3fv("normalMatrix", 1, false, glm::value_ptr(quad.getModelNormalMT()));
                quad.m_model->Draw(shader);
               


                window->swapBuffers();
                glfwPollEvents();
            }
        }
        glfwTerminate();
        return 0;
    }

   
    

}



// All the shadow mapping code that I commented out goes here! I don't want to lose the code I wrote, just in case.

/* float near_plane = 1.0f, far_plane = 7.5f;
            glm::mat4 lightProjection = glm::ortho(-10.0f, 10.0f, 10.0f, -10.0f, near_plane, far_plane);

            glm::mat4 lightView = glm::lookAt(dirLight->transform.globalPosition,
                glm::vec3(0.0f, 0.0f, 0.0f),
                glm::vec3(0.0f, 1.0f, 0.0f));

            glm::mat4 lightSpaceMatrix = lightProjection * lightView;*/


            /*shader.UseShaderProgram();
            shader.setMatrix4fv("lightSpaceMatrix", 1, false, glm::value_ptr(lightSpaceMatrix));
            Shader SMShader;
            SMShader.AttachShaders("Resources/Shaders/ShadowMapping.glsl");
            SMShader.UseShaderProgram();
            SMShader.setMatrix4fv("lightSpaceMatrix", 1, false, glm::value_ptr(lightSpaceMatrix));*/

            /*unsigned int depthMapFBO;
            glGenFramebuffers(1, &depthMapFBO);

            const unsigned int SHADOW_WIDTH = 1024, SHADOW_HEIGHT = 1024;

            unsigned int depthMap;
            GLCall(glGenTextures(1, &depthMap));
            GLCall(glBindTexture(GL_TEXTURE_2D, depthMap));
            GLCall(glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL));
            GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER));
            GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER));
            float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
            GLCall(glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor));
            GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST));
            GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST));

            GLCall(glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO));
            GLCall(glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMap, 0));
            GLCall(glDrawBuffer(GL_NONE));
            GLCall(glReadBuffer(GL_NONE));
            GLCall(glBindFramebuffer(GL_FRAMEBUFFER, 0));*/

// This code is from inside the render loop

            /*glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
                            glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
                            glClear(GL_DEPTH_BUFFER_BIT);
                            glCullFace(GL_FRONT);
                            SMShader.UseShaderProgram();

                            SMShader.setMatrix4fv("model", 1, false, glm::value_ptr(containerMT));
                            container.Draw(SMShader);

                            SMShader.setMatrix4fv("model", 1, false, glm::value_ptr(containerMT1));
                            container.Draw(SMShader);

                            SMShader.setMatrix4fv("model", 1, false, glm::value_ptr(containerMT2));
                            container.Draw(SMShader);

                            SMShader.setMatrix4fv("model", 1, false, glm::value_ptr(ModelMT));
                            model.Draw(SMShader);

                            glBindFramebuffer(GL_FRAMEBUFFER, 0);*/


                            /* glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
                             glViewport(0, 0, window->m_Width, window->m_Height);

                             glCullFace(GL_BACK);
                             glActiveTexture(GL_TEXTURE6);
                             glBindTexture(GL_TEXTURE_2D, depthMap);*/