
#define _USE_MATH_DEFINES

#include <iostream>
#include <glad/glad.h>   
#include <GLFW/glfw3.h>  
#include <cmath>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>  // pour translate, rotate, scale, perspective...
#include <glm/gtc/type_ptr.hpp>          // pour glm::value_ptr
#include <glm/gtx/string_cast.hpp>       // pour afficher les matrices



#include "Shader.h"




void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);


int main()
{
    // ------------------ Initialisation ------------------
    glfwInit();  // Initialise la librairie GLFW

    // Version OpenGL : 3.3 Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

    // Fenêtre GLFW 800*600
    GLFWwindow* window = glfwCreateWindow(800, 800, "LearnOpenGL", nullptr, nullptr);

    // Vérifie que la fenêtre a bien été créée
    if (window == nullptr) {
        std::cout << "Impossible de créer la fenêtre GLFW" << std::endl;
        glfwTerminate(); 
        return -1;
    }

    // Définition du contexte OpenGL
    glfwMakeContextCurrent(window);


    // Associe la fonction callback pour redimensionner la fenêtre
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // ------------------ Chargement de GLAD ------------------
    // Chargement des fonctions GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // Définit la zone de rendu (viewport) au démarrage
    glViewport(0, 0, 800, 800);

    // ------------------ Shaders ------------------
    Shader programShader("vertex.vert", "fragment.frag");


    //------Mise en place du pendule---------

    //Centre (x0, y0)
    float x0 = 0.0f;
    float y0 = 1.0f;

    //Longeur des fil
    const float L1 = 0.5f;
    const float L2 = 0.5f;
    const int segments = 300;
    

    //-------------Les cercles--------------
    // Rappel
    // x = rcos(theta); y rsin(theta)
    // 
    //Cercle de masse m1; (x1, y1); theta1; r1
    std::vector<float> cercle1;

    const float m1 = 0.0f;
    const float r1 = 0.05f;
    float theta1 = 0.0f;
    float x1 = x0 + L1 * sin(theta1);
    float y1 = y0 - L1 * cos(theta1);
    
    
    

    //On crée les coordonées qui vont construire c1
    //Centre du cercle
    cercle1.push_back(x1);
    cercle1.push_back(y1);
    cercle1.push_back(0.0f);

    for (int i = 0; i <= segments;i++) {
        float angle = i * 2.0f * M_PI / segments;
        cercle1.push_back(x1 + r1 * cos(i));
        cercle1.push_back(y1 + r1 * sin(i));
        cercle1.push_back(0.0f);
    }

    //Buffers
    GLuint VAOc1, VBOc1;
    glGenVertexArrays(1, &VAOc1);
    glGenBuffers(1, &VBOc1);

    glBindVertexArray(VAOc1);
    glBindBuffer(GL_ARRAY_BUFFER, VBOc1);

    glBufferData(GL_ARRAY_BUFFER, cercle1.size() * sizeof(float), cercle1.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), 0);

    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);


    //Cercle de masse m2; (x2 y2); theta2; r2
    std::vector<float> cercle2;

    const float m2 = 0.0f;
    const float r2 = 0.05f;
    float theta2 = 0.0f;
    float x2 = x1 + L2 * sin(theta2);
    float y2 = y1 - L2 * cos(theta2);


    

    //On crée les coordonées qui vont construire c2
    //Centre du cercle
    cercle2.push_back(x2);
    cercle2.push_back(y2);
    cercle2.push_back(0.0f);

    for (int i = 0; i <= segments; i++) {
        float angle = i * 2.0f * M_PI / segments;
        cercle2.push_back(x2 + r2 * cos(i));
        cercle2.push_back(y2 + r2 * sin(i));
        cercle2.push_back(0.0f);
    }

    //Buffers
    GLuint VAOc2, VBOc2;
    glGenVertexArrays(1, &VAOc2);
    glGenBuffers(1, &VBOc2);

    glBindVertexArray(VAOc2);
    glBindBuffer(GL_ARRAY_BUFFER, VBOc2);

    glBufferData(GL_ARRAY_BUFFER, cercle2.size() * sizeof(float), cercle2.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), 0);

    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    
    //--------Les lignes----------------
    //Fil L1
    std::vector<float> fil1 = { x0, y0, 0.0f,
                                  x1, y1, 0.0f };

    GLuint VAOl1, VBOl1;
    glGenVertexArrays(1, &VAOl1);
    glGenBuffers(1, &VBOl1);

    glBindVertexArray(VAOl1);
    glBindBuffer(GL_ARRAY_BUFFER,VBOl1);

    glBufferData(GL_ARRAY_BUFFER, fil1.size() * sizeof(float), fil1.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), 0);

    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    //Fil L2
    std::vector<float> fil2 = { x1, y1, 0.0f,
                                  x2, y2, 0.0f };

    GLuint VAOl2, VBOl2;
    glGenVertexArrays(1, &VAOl2);
    glGenBuffers(1, &VBOl2);

    glBindVertexArray(VAOl2);
    glBindBuffer(GL_ARRAY_BUFFER, VBOl2);

    glBufferData(GL_ARRAY_BUFFER, fil2.size() * sizeof(float), fil2.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), 0);

    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // ------------------ Boucle principale ------------------

    while (!glfwWindowShouldClose(window)) {
        //Gérer entrées clavier
        processInput(window);

        //Effacer l’écran avec une couleur donnée (R, G, B, Alpha)
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f); //  vert foncé/bleuâtre
        glClear(GL_COLOR_BUFFER_BIT);          // Nettoyage de la mémoire vidéo

        //Shader
        programShader.use();
        //programShader.setMat4("projection", projection);
        //Dessin
        //L1
        glBindVertexArray(VAOl1);
        glDrawArrays(GL_LINES, 0, 2);
        //C1
        glBindVertexArray(VAOc1);
        glDrawArrays(GL_TRIANGLE_FAN, 0, cercle1.size());

        //L2
        glBindVertexArray(VAOl2);
        glDrawArrays(GL_LINES, 0, 2);
        //C2
        glBindVertexArray(VAOc2);
        glDrawArrays(GL_TRIANGLE_FAN, 0, cercle2.size());

        //Swap buffer
        glfwSwapBuffers(window);

        // Traiter les évènements
        glfwPollEvents();
    }

    // ------------------ Nettoyage ------------------
    glfwTerminate(); // Libère toutes les ressources GLFW
    return 0;
}

// Callback : appelée automatiquement si la fenêtre change de taille
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    // Ajuste la zone de rendu OpenGL à la nouvelle taille de la fenêtre
    glViewport(0, 0, width, height);
}

// Fonction pour gérer les entrées utilisateur
void processInput(GLFWwindow* window) {
    // Si la touche Échap est pressée → on demande la fermeture de la fenêtre
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
}


/*Liste de chose à faire : 


1. Lire les équations du mouvement sur Wikipedia
2. Comprendre RK4 avant de coder
3. Coder la physique d'abord — afficher juste les angles dans le terminal
4. Ajouter le rendu OpenGL ensuite
5. Dessiner la trajectoire avec un buffer de positions


https://en.wikipedia.org/wiki/Double_pendulum

https://www.youtube.com/watch?v=uWzPe_S-RVE✅

https://www.youtube.com/watch?v=IIVjBL3YVLQ



Un pendule attaché à un autre pendule
→ comportement chaotique
→ trajectoire dessinée en temps réel
→ paramètres ajustables (masses, longueurs)

*/