#include "window_manager.h"
#include <GL/glew.h> 
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>
#include <stdexcept>
#include "logger.h"
//#include "event_dispatcher.h"

void WindowManager::init(){
  // Create a GLFW windowed mode window and its OpenGL context
  if (!glfwInit()) {
    LOG(LL::Error, "Failed to initialize GLFW.");
    throw std::runtime_error("Failed to intialize GLFW.");
  }
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  window = glfwCreateWindow(1280, 720, "ImGui OpenGL Example", nullptr, nullptr);
  if (!window) {
    LOG(LL::Error, "Could not create GLFW window!");
    throw std::runtime_error("Could not create GLFW window.");
  }

  bufferResize(1280, 720);
  int windowed_x = 100;
  int windowed_y = 100;
  int windowed_width = 1280;
  int windowed_height = 720;

  //glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

  // Make the OpenGL context current
  glfwMakeContextCurrent(window);
  glfwSwapInterval(1);  // Enable vsync
 
  // Initialize GLEW (after making the OpenGL context current)
  glewExperimental = GL_TRUE;  // Enable modern OpenGL features
  if (glewInit() != GLEW_OK) {
    LOG(LL::Error, "Failed to initialize GLEW.");
    throw std::runtime_error("Failed to intialize GLEW.");
  }

  // ImGUI calls
  ImGui::CreateContext();
  ImGui::StyleColorsDark();

  // Setup ImGui platform bindings (GLFW) and renderer bindings (OpenGL)
  ImGui_ImplGlfw_InitForOpenGL(window, true);
  ImGui_ImplOpenGL3_Init("#version 460");  // You may need to specify your OpenGL version
  LOG(LL::Info, "Window manager initialized.");

  // Register events
  //EVENT_DISPATCHER.subscribe<ResizeScreenEvent>(
      //std::bind(&WindowManager::handleScreenResizeEvent, this, std::placeholders::_1));

}

void WindowManager::shutdown(){
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
  if(window){
    glfwDestroyWindow(window);
    window = nullptr;
  }
  glfwTerminate();
  LOG(LL::Info, "Window manager shutdown.");
}

void WindowManager::pollEvents(ApplicationSettings& settings){
  // poll events
  glfwPollEvents();

  if(glfwWindowShouldClose(window)){
    settings.should_close = true;
  }

  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glViewport(0, 0, buffer_width, buffer_height);
}

void WindowManager::renderWidgets(){
  // None at the moment
}

void WindowManager::preRender(){
  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplGlfw_NewFrame();
  ImGui::NewFrame();
  ImGui::Render();
}

void WindowManager::postRender(){
  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
  // Swap buffers
  glFinish(); // Fixme remove
  glfwSwapBuffers(window);
}

void WindowManager::bufferResize(int width, int height){
  glViewport(0, 0, width, height);
  buffer_width = width;
  buffer_height = height;
}

GLFWwindow* WindowManager::getWindow(){
  return window;
}

void WindowManager::makeFullScreen(){
  LOG(LL::Verbose, "Making full screen...");
  glfwGetWindowPos(window, &windowed_x, &windowed_y);
  glfwGetWindowSize(window, &windowed_width, &windowed_height);

  GLFWmonitor* monitor = glfwGetPrimaryMonitor();
  const GLFWvidmode* mode = glfwGetVideoMode(monitor);
  glfwSetWindowMonitor(
      window,
      monitor,
      0, 0,
      mode->width,
      mode->height,
      mode->refreshRate
  );
  bufferResize(mode->width, mode->height);

}

void WindowManager::makeWindowed(){
  LOG(LL::Verbose, "Making windowed..");
  glfwSetWindowMonitor(
      window,
      nullptr,
      windowed_x,
      windowed_y,
      windowed_width,
      windowed_height,
      GLFW_DONT_CARE
  );
  bufferResize(windowed_width, windowed_height);
}


