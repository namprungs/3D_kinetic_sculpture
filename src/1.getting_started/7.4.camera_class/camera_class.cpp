#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stb_image.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <learnopengl/filesystem.h>
#include <learnopengl/shader_m.h>
#include <learnopengl/camera.h>

#include <iostream>
#include <cmath>

// callbacks
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);

// settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// camera
Camera camera(glm::vec3(0.0f, 0.0f, 6.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

// timing
float deltaTime = 0.0f;
float lastFrame = 0.0f;

static unsigned int loadTexture(const char* path, bool alpha);

int main()
{
    // glfw init
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Kinetic Sculpture (No Lighting)", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD\n";
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    // shaders
    Shader ourShader("7.4.camera.vs", "7.4.camera.fs");

    // cube geometry (pos + texcoord)
    float vertices[] = {
        -0.5f,-0.5f,-0.5f, 0.0f,0.0f,
         0.5f,-0.5f,-0.5f, 1.0f,0.0f,
         0.5f, 0.5f,-0.5f, 1.0f,1.0f,
         0.5f, 0.5f,-0.5f, 1.0f,1.0f,
        -0.5f, 0.5f,-0.5f, 0.0f,1.0f,
        -0.5f,-0.5f,-0.5f, 0.0f,0.0f,

        -0.5f,-0.5f, 0.5f, 0.0f,0.0f,
         0.5f,-0.5f, 0.5f, 1.0f,0.0f,
         0.5f, 0.5f, 0.5f, 1.0f,1.0f,
         0.5f, 0.5f, 0.5f, 1.0f,1.0f,
        -0.5f, 0.5f, 0.5f, 0.0f,1.0f,
        -0.5f,-0.5f, 0.5f, 0.0f,0.0f,

        -0.5f, 0.5f, 0.5f, 1.0f,0.0f,
        -0.5f, 0.5f,-0.5f, 1.0f,1.0f,
        -0.5f,-0.5f,-0.5f, 0.0f,1.0f,
        -0.5f,-0.5f,-0.5f, 0.0f,1.0f,
        -0.5f,-0.5f, 0.5f, 0.0f,0.0f,
        -0.5f, 0.5f, 0.5f, 1.0f,0.0f,

         0.5f, 0.5f, 0.5f, 1.0f,0.0f,
         0.5f, 0.5f,-0.5f, 1.0f,1.0f,
         0.5f,-0.5f,-0.5f, 0.0f,1.0f,
         0.5f,-0.5f,-0.5f, 0.0f,1.0f,
         0.5f,-0.5f, 0.5f, 0.0f,0.0f,
         0.5f, 0.5f, 0.5f, 1.0f,0.0f,

        -0.5f,-0.5f,-0.5f, 0.0f,1.0f,
         0.5f,-0.5f,-0.5f, 1.0f,1.0f,
         0.5f,-0.5f, 0.5f, 1.0f,0.0f,
         0.5f,-0.5f, 0.5f, 1.0f,0.0f,
        -0.5f,-0.5f, 0.5f, 0.0f,0.0f,
        -0.5f,-0.5f,-0.5f, 0.0f,1.0f,

        -0.5f, 0.5f,-0.5f, 0.0f,1.0f,
         0.5f, 0.5f,-0.5f, 1.0f,1.0f,
         0.5f, 0.5f, 0.5f, 1.0f,0.0f,
         0.5f, 0.5f, 0.5f, 1.0f,0.0f,
        -0.5f, 0.5f, 0.5f, 0.0f,0.0f,
        -0.5f, 0.5f,-0.5f, 0.0f,1.0f
    };

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // textures
    unsigned int texture1 = loadTexture(FileSystem::getPath("resources/textures/container.jpg").c_str(), false);
    unsigned int texture2 = loadTexture(FileSystem::getPath("resources/textures/container2.png").c_str(), true);

    ourShader.use();
    ourShader.setInt("texture1", 0);
    ourShader.setInt("texture2", 1);

    // helper to draw one cube with given model matrix + mixValue
    auto drawCube = [&](const glm::mat4& model, float mixValue)
        {
            ourShader.setMat4("model", model);
            ourShader.setFloat("mixValue", mixValue);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        };

    // render loop
    while (!glfwWindowShouldClose(window))
    {
        // timing
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);

        glClearColor(0.08f, 0.09f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture1);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, texture2);

        ourShader.use();

        // projection/view
        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom),
            (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        ourShader.setMat4("projection", projection);

        glm::mat4 view = camera.GetViewMatrix();
        ourShader.setMat4("view", view);

        glBindVertexArray(VAO);

        // ============================
        // KINETIC SCULPTURE (NO LIGHT)
        // Hierarchical transforms:
        // base -> arm1 -> arm2 -> bob
        // ============================

        float t = currentFrame;

        // 1) Base (big, slow rotate)
        glm::mat4 base = glm::mat4(1.0f);
        base = glm::translate(base, glm::vec3(0.0f, -1.0f, 0.0f));
        base = glm::rotate(base, t * 0.6f, glm::vec3(0.0f, 1.0f, 0.0f));
        glm::mat4 baseDraw = glm::scale(base, glm::vec3(2.4f, 0.25f, 2.4f));
        drawCube(baseDraw, 0.05f);

        // 2) Pillar (attached to base)
        glm::mat4 pillar = base;
        pillar = glm::translate(pillar, glm::vec3(0.0f, 1.2f, 0.0f));
        glm::mat4 pillarDraw = glm::scale(pillar, glm::vec3(0.35f, 2.2f, 0.35f));
        drawCube(pillarDraw, 0.15f);

        // 3) Arm1 (hinge at top, swings)
        glm::mat4 arm1 = pillar;
        arm1 = glm::translate(arm1, glm::vec3(0.0f, 1.2f, 0.0f));

        float swing1 = 0.9f * std::sin(t * 1.2f);
        arm1 = glm::rotate(arm1, swing1, glm::vec3(0.0f, 0.0f, 1.0f));
        arm1 = glm::translate(arm1, glm::vec3(1.4f, 0.0f, 0.0f)); // move half-length outward

        glm::mat4 arm1Draw = glm::scale(arm1, glm::vec3(2.8f, 0.18f, 0.18f));
        drawCube(arm1Draw, 0.35f);

        // 4) Joint cube at end of arm1
        glm::mat4 joint1 = arm1;
        joint1 = glm::translate(joint1, glm::vec3(1.4f, 0.0f, 0.0f)); // to end (because arm1 already moved half-length)
        glm::mat4 joint1Draw = glm::scale(joint1, glm::vec3(0.25f, 0.25f, 0.25f));
        drawCube(joint1Draw, 0.55f);

        // 5) Arm2 (attached to joint1, rotates different axis)
        glm::mat4 arm2 = joint1;
        float twist = t * 2.0f;
        arm2 = glm::rotate(arm2, twist, glm::vec3(1.0f, 0.0f, 0.0f));
        arm2 = glm::rotate(arm2, 0.6f * std::sin(t * 1.7f), glm::vec3(0.0f, 1.0f, 0.0f));
        arm2 = glm::translate(arm2, glm::vec3(0.0f, -1.1f, 0.0f)); // hang down

        glm::mat4 arm2Draw = glm::scale(arm2, glm::vec3(0.18f, 2.2f, 0.18f));
        drawCube(arm2Draw, 0.25f);

        // 6) Bob (pendulum weight) at end of arm2
        glm::mat4 bob = arm2;
        bob = glm::translate(bob, glm::vec3(0.0f, -1.1f, 0.0f));
        float pulse = 0.15f * std::sin(t * 3.0f) + 1.0f;
        glm::mat4 bobDraw = glm::scale(bob, glm::vec3(0.55f * pulse, 0.55f, 0.55f * pulse));
        drawCube(bobDraw, 0.75f);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);

    glfwTerminate();
    return 0;
}

static unsigned int loadTexture(const char* path, bool alpha)
{
    unsigned int textureID;
    glGenTextures(1, &textureID);

    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(path, &width, &height, &nrChannels, 0);

    if (data)
    {
        GLenum format = alpha ? GL_RGBA : GL_RGB;
        glBindTexture(GL_TEXTURE_2D, textureID);

        // IMPORTANT: internalFormat should match format if alpha
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    }
    else
    {
        std::cout << "Failed to load texture: " << path << "\n";
        stbi_image_free(data);
    }

    return textureID;
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow* window, double /*xoffset*/, double yoffset)
{
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}
