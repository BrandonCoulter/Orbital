#include <iostream>
#include <vector>

#include "body_labels.hpp"
#include "camera.hpp"
#include "celestial_body.hpp"
#include "circle.hpp"
#include "inputs.hpp"
#include "grid.hpp"
#include "ui.hpp"
#include "window.hpp"
#include "window_context.hpp"

float scaleRadius(float radius, float sunRadius){
    return radius * (sunRadius / 695700.0f); // Scale the radius based on the sun's radius
}

float scaleDistance(float distance, float sunRadius){
    float scaleFactor = 695700.0f / sunRadius; // Scale factor based on the sun's radius
    return (distance / scaleFactor) / 10.0f; // Scale the distance based on the scale factor
}

void configureSceneLighting(bool perspectiveMode) {
    if (!perspectiveMode) {
        glDisable(GL_LIGHTING);
        glDisable(GL_LIGHT0);
        return;
    }

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);

    const GLfloat ambient[]  = {0.20f, 0.20f, 0.24f, 1.0f};
    const GLfloat diffuse[]  = {0.95f, 0.92f, 0.85f, 1.0f};
    const GLfloat specular[] = {0.50f, 0.50f, 0.50f, 1.0f};

    const GLfloat direction[] = {
        -0.45f,
         0.75f,
         0.55f,
         0.0f
    };

    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
    glLightfv(GL_LIGHT0, GL_POSITION, direction);

    const GLfloat materialSpecular[] = {
        0.35f,
        0.35f,
        0.35f,
        1.0f
    };

    glMaterialfv(
        GL_FRONT_AND_BACK,
        GL_SPECULAR,
        materialSpecular
    );

    glMaterialf(
        GL_FRONT_AND_BACK,
        GL_SHININESS,
        28.0f
    );
}

int main(){

    // Initalize variables
    GLFWwindow* window = createWindow();
    if (!window)
    {
        return -1;
    }

    Camera camera; // Create a camera object to handle movement and zoom
    UI ui; // Create a UI object to handle the user interface
    // Array of celestial bodies with their respective properties
    std::vector<CelestialBody> celestialBodies;

    WindowContext context;
    context.camera = &camera;
    context.celestialBodies = &celestialBodies;
    context.ui = &ui;

    // Configure input callback frunctions for mouse and scroll events
    glfwSetWindowUserPointer(window, &context); // Set the camera as the user pointer for the window

    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetScrollCallback(window, scrollCallback); // Set the scroll callback for zooming

    // Must initialize after callbacks are set, otherwise the UI will not be able to capture mouse events
    context.ui->init(window); // Initialize the UI with the created window

    // Get the center coordinates of the window and set the initial camera position
    // getWindowCenter(window, centerX, centerY);
    camera.setPosition(0.0f, 0.0f, 0.0f);
    camera.setZoom(gZoom);

    // Initialize celestial bodies
    float sunRadius = 1000.0f; // Set the radius of the sun
    const float worldX = 0.0f;
    const float worldY = 0.0f;
    CelestialBody sun("sun", 1.989e30f, sunRadius, worldX, worldY, 0.0f); // Create a celestial body for the sun with mass and radius
    CelestialBody mercury("mercury", 3.285e23f, scaleRadius(2440, sunRadius), worldX + scaleDistance(57909050, sunRadius), worldY, 0.0f); // Create a celestial body for Mercury with mass, radius, and position
    CelestialBody venus("venus", 4.867e24f, scaleRadius(6052, sunRadius), worldX + scaleDistance(108208000, sunRadius), worldY, 0.0f); // Create a celestial body for Venus with mass, radius, and position
    CelestialBody earth("earth", 5.972e24f, scaleRadius(6371, sunRadius), worldX + scaleDistance(149598023, sunRadius), worldY, 0.0f); // Create a celestial body for Earth with mass, radius, and position
    CelestialBody mars("mars", 6.39e23f, scaleRadius(3390, sunRadius), worldX + scaleDistance(227939366, sunRadius), worldY, 0.0f); // Create a celestial body for Mars with mass, radius, and position
    CelestialBody jupiter("jupiter", 1.898e27f, scaleRadius(69911, sunRadius), worldX + scaleDistance(778479000, sunRadius), worldY, 0.0f); // Create a celestial body for Jupiter with mass, radius, and position
    CelestialBody saturn("saturn", 5.683e26f, scaleRadius(58232, sunRadius), worldX + scaleDistance(1433531000, sunRadius), worldY, 0.0f); // Create a celestial body for Saturn with mass, radius, and position
    CelestialBody uranus("uranus", 8.681e25f, scaleRadius(25362, sunRadius), worldX + scaleDistance(2872463000, sunRadius), worldY, 0.0f); // Create a celestial body for Uranus with mass, radius, and position
    CelestialBody neptune("neptune", 1.024e26f, scaleRadius(24622, sunRadius), worldX + scaleDistance(4495100000, sunRadius), worldY, 0.0f); // Create a celestial body for Neptune with mass, radius, and position
    CelestialBody pluto("pluto", 1.3e22f, scaleRadius(1188, sunRadius), worldX + scaleDistance(5906380000, sunRadius), worldY, 0.0f); // Create a celestial body for Pluto with mass, radius, and position

    // Set colors for each celestial body
    sun.setColor(0.95f, 0.75f, 0.5f);           // Sun Color
    mercury.setColor(0.65f, 0.65f, 0.67f);      // Mercury Color
    venus.setColor(0.92f, 0.88f, 0.78f);        // Venus Color
    earth.setColor(0.2f, 0.45f, 0.75f);         // Earth Color
    mars.setColor(0.78f, 0.35f, 0.22f);         // Mars Color
    jupiter.setColor(0.82f, 0.70f, 0.54f);      // Jupiter Color
    saturn.setColor(0.88f, 0.82f, 0.62f);       // Saturn Color
    uranus.setColor(0.65f, 0.85f, 0.88f);       // Uranus Color
    neptune.setColor(0.28f, 0.48f, 0.92f);      // Neptune Color
    pluto.setColor(0.70f, 0.62f, 0.55f);        // Pluto Color

    celestialBodies.push_back(sun);
    celestialBodies.push_back(mercury);
    celestialBodies.push_back(venus);
    celestialBodies.push_back(earth);
    celestialBodies.push_back(mars);
    celestialBodies.push_back(jupiter);
    celestialBodies.push_back(saturn);
    celestialBodies.push_back(uranus);
    celestialBodies.push_back(neptune);
    celestialBodies.push_back(pluto);

    glClearColor(0.08f, 0.09f, 0.12f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    while (!glfwWindowShouldClose(window))
    {
        // Start the UI frame first so any slider changes are applied before movement
        // for the current frame.
        ui.beginFrame();
        ui.render(
            camera,
            gZoom,
            moveStep,
            celestialBodies,
            context.selectedBodyIndex);

        // Process input for moving the window
        processInput(window, camera);
        processTranslate(window, camera);
        processOrbit(window, camera);

        configureProjection(window, camera);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        camera.update();
        configureSceneLighting(camera.isPerspective());

        // Restore the intended lighting state after drawing the grid.
        configureSceneLighting(camera.isPerspective());

        for (const auto& body : celestialBodies) {
            body.draw(camera.isPerspective());
        }

        if (UI::showBodyLabels) {
            int windowWidth = 0;
            int windowHeight = 0;
            int framebufferWidth = 0;
            int framebufferHeight = 0;

            glfwGetWindowSize(
                window,
                &windowWidth,
                &windowHeight);

            glfwGetFramebufferSize(
                window,
                &framebufferWidth,
                &framebufferHeight);

            for (const auto& body : celestialBodies) {
                drawBodyLabel(
                    body,
                    windowWidth,
                    windowHeight,
                    framebufferWidth,
                    framebufferHeight);
            }

            if (context.selectedBodyIndex >= 0 &&
                context.selectedBodyIndex <
                    static_cast<int>(celestialBodies.size()))
            {
                drawBodySelectionIndicator(
                    celestialBodies[static_cast<std::size_t>(context.selectedBodyIndex)],
                    windowWidth,
                    windowHeight,
                    framebufferWidth,
                    framebufferHeight);
            }
        }

        // Draw the grid if enabled in the UI
        if (UI::showGrid) {
            drawGrid(
                camera.isPerspective(),
                camera.getX(),
                camera.getY(),
                camera.getZ()
            );
        }

        // Finished rendering the UI after drawing the celestial bodies to ensure it appears on top
        ui.endFrame();
        
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    destroyWindow(window);
    return 0;

}