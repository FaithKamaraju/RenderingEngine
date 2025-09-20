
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

unsigned int quadVAO = 0;
unsigned int quadVBO;
void renderQuad()
{
    if (quadVAO == 0)
    {
        float quadVertices[] = {
            // positions        // texture Coords
            -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,
            -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
             1.0f,  1.0f, 0.0f, 1.0f, 1.0f,
             1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        };
        // setup plane VAO
        glGenVertexArrays(1, &quadVAO);
        glGenBuffers(1, &quadVBO);
        glBindVertexArray(quadVAO);
        glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    }
    glBindVertexArray(quadVAO);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBindVertexArray(0);
}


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
            GLCall(glEnable(GL_CULL_FACE));


            Model model("Resources/Models/Basic/Quad/Quad.obj");
            glm::mat4 ModelMT = glm::mat4(1.0f);
            ModelMT = glm::translate(ModelMT, glm::vec3(0.f, -0.5f, 0.f));
            ModelMT = glm::scale(ModelMT, glm::vec3(20.f));
            glm::mat3 NormalMT = glm::mat3(glm::transpose(glm::inverse(ModelMT)));

            Model container("Resources/Models/Basic/Cube/Cube.obj");
            glm::mat4 containerMT = glm::mat4(1.0f);
            containerMT = glm::translate(containerMT, glm::vec3(3.f, 2.5f, 0.f));
            containerMT = glm::scale(containerMT, glm::vec3(1.f));
            glm::mat3 containerNormalMT = glm::mat3(glm::transpose(glm::inverse(containerMT)));

            glm::mat4 containerMT1 = glm::mat4(1.0f);
            containerMT1 = glm::translate(containerMT1, glm::vec3(5.f, 2.5f, 2.f));
            containerMT1 = glm::rotate(containerMT1, glm::radians(45.f), glm::vec3(1.f, 0.f, 0.f));
            containerMT1 = glm::scale(containerMT1, glm::vec3(1.f));
            glm::mat3 containerNormalMT1 = glm::mat3(glm::transpose(glm::inverse(containerMT1)));

            glm::mat4 containerMT2 = glm::mat4(1.0f);
            containerMT2 = glm::translate(containerMT2, glm::vec3(2.f, 1.5f, 5.f));
            containerMT2 = glm::rotate(containerMT2, glm::radians(45.f), glm::vec3(1.f, 0.f, 0.f));
            containerMT2 = glm::scale(containerMT2, glm::vec3(1.f));
            glm::mat3 containerNormalMT2 = glm::mat3(glm::transpose(glm::inverse(containerMT2)));



            Shader shader;
            shader.AttachShaders("Resources/Shaders/BasicShader.shader");
            shader.UseShaderProgram();
            shader.setInt("shadowMap", 6);
            GLCall(unsigned int MatricesBlockIndex = glGetUniformBlockIndex(shader.m_ShaderProgramID, "CameraData"));
            GLCall(glUniformBlockBinding(shader.m_ShaderProgramID, MatricesBlockIndex, BPI_GlobalCameraMatrices));

            GLCall(unsigned int DirLightBlockIndex = glGetUniformBlockIndex(shader.m_ShaderProgramID, "DirectionalLight"));
            GLCall(glUniformBlockBinding(shader.m_ShaderProgramID, DirLightBlockIndex, BPI_DirLight));

            GLCall(unsigned int LightsBlockIndex = glGetUniformBlockIndex(shader.m_ShaderProgramID, "Lights"));
            GLCall(glUniformBlockBinding(shader.m_ShaderProgramID, LightsBlockIndex, BPI_Lights));

            Shader SMShader;
            SMShader.AttachShaders("Resources/Shaders/ShadowMapping.shader");

            SMShader.UseShaderProgram();
            SMShader.setInt("depthMap", 6);
            

            auto dirLight = std::make_shared<DirectionalLight>();
            dirLight->setPositionGlobal(3.f, 3.f, 3.f);

            float near_plane = 1.0f, far_plane = 10.f;
            glm::mat4 lightProjection = glm::ortho(-5.0f, 5.0f, -5.0f, 5.0f, near_plane, far_plane);

            glm::mat4 lightView = glm::lookAt(dirLight->transform.globalPosition,
                glm::vec3(0.0f, 0.0f, 0.0f),
                glm::vec3(0.0f, 1.0f, 0.0f));

            glm::mat4 lightSpaceMatrix = lightProjection * lightView;
            /*auto pointLight = std::make_shared<PointLight>();
            pointLight->setPositionGlobal(-2.f, 7.5f, 0.0f);*/


            unsigned int depthMapFBO;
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
            GLCall(glBindFramebuffer(GL_FRAMEBUFFER, 0));



            std::unique_ptr<Camera> camera = std::make_unique<Camera>(window, 60.0f);
            camera->translateGlobal(9.5f, 9.5f, 9.5f);

            camera->beginPlay();
            //pointLight->beginPlay();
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
                glCullFace(GL_FRONT);
                //glCullFace(GL_BACK);
                glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
                glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
                glClear(GL_DEPTH_BUFFER_BIT);
                SMShader.UseShaderProgram();
                SMShader.setMatrix4fv("model", 1, false, glm::value_ptr(ModelMT));
                SMShader.setMatrix4fv("lightSpaceMatrix", 1, false, glm::value_ptr(lightSpaceMatrix));
                model.Draw(SMShader);

                SMShader.setMatrix4fv("model", 1, false, glm::value_ptr(containerMT));
                SMShader.setMatrix4fv("lightSpaceMatrix", 1, false, glm::value_ptr(lightSpaceMatrix));
                container.Draw(SMShader);

                SMShader.setMatrix4fv("model", 1, false, glm::value_ptr(containerMT1));
                SMShader.setMatrix4fv("lightSpaceMatrix", 1, false, glm::value_ptr(lightSpaceMatrix));
                container.Draw(SMShader);

                SMShader.setMatrix4fv("model", 1, false, glm::value_ptr(containerMT2));
                SMShader.setMatrix4fv("lightSpaceMatrix", 1, false, glm::value_ptr(lightSpaceMatrix));
                container.Draw(SMShader);

                glBindFramebuffer(GL_FRAMEBUFFER, 0);


                glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
                glViewport(0, 0, window->m_Width, window->m_Height);
                glCullFace(GL_BACK);
                glActiveTexture(GL_TEXTURE6);
                glBindTexture(GL_TEXTURE_2D, depthMap);
                /*SMDShader.UseShaderProgram();
                renderQuad();*/
                shader.UseShaderProgram();
                shader.setMatrix4fv("model", 1, false, glm::value_ptr(ModelMT));
                shader.setMatrix3fv("normalMatrix", 1, false, glm::value_ptr(NormalMT));
                shader.setMatrix4fv("lightSpaceMatrix", 1, false, glm::value_ptr(lightSpaceMatrix));
                model.Draw(shader);
                
                shader.setMatrix4fv("model", 1, false, glm::value_ptr(containerMT));
                shader.setMatrix3fv("normalMatrix", 1, false, glm::value_ptr(containerNormalMT));
                shader.setMatrix4fv("lightSpaceMatrix", 1, false, glm::value_ptr(lightSpaceMatrix));
                container.Draw(shader);

                shader.setMatrix4fv("model", 1, false, glm::value_ptr(containerMT1));
                shader.setMatrix3fv("normalMatrix", 1, false, glm::value_ptr(containerNormalMT1));
                shader.setMatrix4fv("lightSpaceMatrix", 1, false, glm::value_ptr(lightSpaceMatrix));
                container.Draw(shader);

                shader.setMatrix4fv("model", 1, false, glm::value_ptr(containerMT2));
                shader.setMatrix3fv("normalMatrix", 1, false, glm::value_ptr(containerNormalMT2));
                shader.setMatrix4fv("lightSpaceMatrix", 1, false, glm::value_ptr(lightSpaceMatrix));
                container.Draw(shader);

                window->swapBuffers();


                glfwPollEvents();
            }
        }
        glfwTerminate();
        return 0;
    }

   
    

}

