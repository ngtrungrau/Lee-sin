#pragma once
#include <glew.h>
#include <glfw3.h>
#include<iostream>
#include"Vertex.h"
#include"VertexBuffer.h"
#include"IndexBuffer.h"
#include"Texture.h"
#include"Renderer.h"
#include"Debug.h"
#include"Shader.h"
#include"VaoLayout.h"
#include"Maths.h"
#include"Vao.h"
#include<thread>
#include<chrono>
#include"Platform.h"
#include"DeltaTime.h"
#include"KeyBoard.h"
bool Initial(GLFWwindow* &window);