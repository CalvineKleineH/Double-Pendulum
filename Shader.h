#pragma once

// Pour utiliser les fonctions OpenGL
#include <glad/glad.h>

// Gestion des fichiers et chaînes
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <vector>

#define GLM_ENABLE_EXPERIMENTAL
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"  // pour translate, rotate, scale, perspective...
#include "glm/gtc/type_ptr.hpp"          // pour glm::value_ptr
#include "glm/gtx/string_cast.hpp" 


class Shader {
private:
    GLuint ID; // Identifiant du programme shader

public:
    // --- Constructeur : charge et compile les shaders ---
    Shader(const char* vertexPath, const char* fragmentPath);

    // --- Activation du shader ---
    void use() const;

    // --- Méthodes pour modifier les variables uniform ---
    void setBool(const std::string& name, bool value) const;          // 1i
    void setInt(const std::string& name, int value) const;            // 1i
    void setFloat(const std::string& name, float value) const;        // 1f

    // --- Vecteurs ---
    void setVec2(const std::string& name, const glm::vec2& value) const;
    void setVec2(const std::string& name, float x, float y) const;

    void setVec3(const std::string& name, const glm::vec3& value) const;
    void setVec3(const std::string& name, float x, float y, float z) const;

    void setVec4(const std::string& name, const glm::vec4& value) const;
    void setVec4(const std::string& name, float x, float y, float z, float w) const;

    // --- Matrices ---
    void setMat2(const std::string& name, const glm::mat2& mat) const;
    void setMat3(const std::string& name, const glm::mat3& mat) const;
    void setMat4(const std::string& name, const glm::mat4& mat) const;

    // --- Getter facultatif ---
    GLuint getID() const { return ID; }
};
