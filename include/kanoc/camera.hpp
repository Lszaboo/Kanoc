#pragma once

#include "kanoc/glfw_module.hpp"

#include <glm/ext/scalar_constants.hpp>
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/trigonometric.hpp>


class CameraMatrices{
    public:
        glm::vec3 eye = glm::vec3(0,5,5);
        glm::vec3 at = glm::vec3(0);
        glm::vec3 up = glm::vec3(0,0,1);

        float fovy = glm::radians(90.0f);
        float aspect = 1.0;
        float near = 0.1;
        float far = 32.0;

        glm::mat4 view = {};
        glm::mat4 projection = {};
        glm::mat4 vp = {};
        glm::mat4 vpinv = {};

        void update();
};

class FPSFreeCam{
    public:
        CameraMatrices* camMats;

        double alpha = 0.0;
        double beta = 0.0;
        double sensitivity = 1.0;

        glm::vec3 motion;
        double speed = 1.0;

        glm::vec3 forward;
        glm::vec3 left;
        glm::vec3 up;

        bool moveCam = false;

        void addUpRotation(float alfaRot);
        void addLeftRotation(float betaRot);


        void addForwardMotion(float forwardMotion);
        void addLeftMotion(float leftMotion);
        void addUpMotion(float upMotion);

        void Init(CameraMatrices* camMats);
        void update(double deltaTime);

        void cursorPosChanged(glm::vec2 oldRawCursorPos, glm::vec2 newRawCursorPos);
        void keyPressed(GLFWModule& glfwmod,int key);
        void keyReleased(int key);

    protected:
        void updateDirections();
};
