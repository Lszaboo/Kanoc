#include "kanoc/camera.hpp"
#include "kanoc/glfw_module.hpp"

#include <cmath>

#include <GLFW/glfw3.h>

#include <glm/common.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/quaternion_common.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

void CameraMatrices::update(){
    view = glm::lookAt(eye, at, up);
    projection = glm::perspectiveRH_ZO(fovy, aspect, near, far);

    vp = projection * view;
    vpinv = glm::inverse(vp);
}



void FPSFreeCam::Init(CameraMatrices *camMats){
    this->camMats = camMats;

    glm::vec3 direction = glm::normalize(camMats->at - camMats->eye);

    alpha = acos(direction.y);
    beta = atan2(direction.z, direction.x);

    updateDirections();
}

void FPSFreeCam::cursorPosChanged(glm::vec2 oldRawCursorPos, glm::vec2 newRawCursorPos){
    if (moveCam) {
        glm::vec2 rot = newRawCursorPos - oldRawCursorPos;
        addUpRotation(rot.y);
        addLeftRotation(rot.x);
    }
}

void FPSFreeCam::keyPressed(GLFWModule& glfwmod, int key){
    if (key == GLFW_KEY_W) {
        addForwardMotion(1);
    }else if (key == GLFW_KEY_S) {
        addForwardMotion(-1);
    }else if (key == GLFW_KEY_A) {
        addLeftMotion(1);
    }else if (key == GLFW_KEY_D) {
        addLeftMotion(-1);
    }else if (key == GLFW_KEY_E) {
        addUpMotion(1);
    }else if (key == GLFW_KEY_Q) {
        addUpMotion(-1);
    }else if (key == GLFW_KEY_H) {
        moveCam = !moveCam;
        glfwmod.changeCursorVisinility(moveCam);
    }
}

void FPSFreeCam::keyReleased(int key){
    if (key == GLFW_KEY_W) {
        addForwardMotion(-1);
    }else if (key == GLFW_KEY_S) {
        addForwardMotion(1);
    }else if (key == GLFW_KEY_A) {
        addLeftMotion(-1);
    }else if (key == GLFW_KEY_D) {
        addLeftMotion(1);
    }else if (key == GLFW_KEY_E) {
        addUpMotion(-1);
    }else if (key == GLFW_KEY_Q) {
        addUpMotion(1);
    }
}

void FPSFreeCam::addUpRotation(float alfaRot){
    alpha += alfaRot * sensitivity;
    alpha = glm::clamp(alpha, glm::radians(0.01), glm::radians(179.9));
}

void FPSFreeCam::addLeftRotation(float betaRot){
    beta += betaRot * sensitivity;
}

void FPSFreeCam::addForwardMotion(float forwardMotion){
    motion.x += forwardMotion;
}

void FPSFreeCam::addLeftMotion(float leftMotion){
    motion.y += leftMotion;
}

void FPSFreeCam::addUpMotion(float upMotion){
    motion.z += upMotion;
}

void FPSFreeCam::update(double deltaTime){
    updateDirections();

    camMats->eye += (forward * motion.x + left * motion.y + up * motion.z) * static_cast<float>(deltaTime * speed);
    camMats->at = camMats->eye + forward;
}

void FPSFreeCam::updateDirections(){
    forward = glm::vec3(
        sin(alpha) * cos(beta),
        cos(alpha),
        sin(alpha) * sin(beta)
    );
    left =  glm::cross(camMats->up, forward);
    up = camMats->up;
}
