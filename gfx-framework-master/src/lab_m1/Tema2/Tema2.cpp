#include "lab_m1/Tema2/Tema2.h"

#include <vector>
#include <string>
#include <iostream>
#include <cmath>

using namespace std;
using namespace m1;


/*
 *  To find out more about `FrameStart`, `Update`, `FrameEnd`
 *  and the order in which they are called, see `world.cpp`.
 */


Tema2::Tema2()
{
}


Tema2::~Tema2()
{
}


void Tema2::Init()
{
    srand(time(nullptr));
    renderCameraTarget = false;
    loops = 0;
    camera = new implemented::Cam();
    minimap = new implemented::Cam();
    camera->Set(glm::vec3(0, 20, 40), glm::vec3(0, 1, 0), glm::vec3(0, 1, 0));
    minimap->Set(glm::vec3(0, 50, 0), glm::vec3(0, 0, 0), glm::vec3(0, 0, -1));
    std::string projectPath = PATH_JOIN(window->props.selfDir, "");
    textRenderer = new gfxc::TextRenderer(projectPath, window->GetResolution().x, window->GetResolution().y);
    textRenderer->Load(PATH_JOIN(projectPath, RESOURCE_PATH::FONTS, "Hack-Bold.ttf"), 48);
    fov = 60;
    train.progress = 0;
    train.speed = 2.0f;
    car1.progress = 0;
    car1.speed = 2.0f;
    trolley.progress = 0;
    trolley.speed = 4;
    switch1 = false;
    switch2 = false;

    BuildRailRoad();
    train.isMoving = true;
    train.pos = railroad->startPos;
    train.rail = railroad;
    car1.isMoving = true;
    car1.pos = car1rail->startPos;
    car1.rail = car1rail;
    trolley.isMoving = true;
    trolley.pos = centralstation->next->endPos;
    trolley.rail = centralstation->next;

    breakPeriod = 10;
    breakTimer = 0;
    brokeCount = 0;
    stationTimer = 0;
    stationPeriod = 2;
    train.inStation = false;
    waitPeriod = 10;
    waitTimer = 0;
    repairPeriod = 1;
    repairTimer = 0;
    game_state = 0;
    inRepair = false;
    lever_angle = 90;
    lever_movement = 90;
    trolley_pov = false;

    

    {
        Mesh* mesh = new Mesh("box");
        mesh->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "box.obj");
        meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Mesh* mesh = new Mesh("cone");
        mesh->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "cone.obj");
        meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Mesh* mesh = new Mesh("cylinder");
        mesh->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "cylinder.obj");
        meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Mesh* mesh = new Mesh("plane");
        mesh->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "plane50.obj");
        meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Shader* shader = new Shader("TrainShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "VertexShader.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "FragmentShader.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }
    
    projectionMatrix = glm::perspective(RADIANS(fov), 16.0f / 9.0f, 1.0f, 300.0f);
    projectionMinimap = glm::ortho(-30.0f, 30.0f, -30.0f, 30.0f, 0.1f, 100.f);

}


void Tema2::FrameStart()
{
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();

    glViewport(0, 0, resolution.x, resolution.y);
}

void Tema2::Update(float deltaTimeSeconds) {
    if (game_state == 0) {
        RailMaintenance(deltaTimeSeconds);
    }
    else {
        GameOver(deltaTimeSeconds);
    }
}

void Tema2::RailMaintenance(float deltaTimeSeconds)
{
    // Change perspective (see entire map vs follow trolley)
    if (trolley_pov && game_state == 0) {
        camera->Set(trolley.pos - 5.0f * trolley.rail->dir + glm::vec3(0, 2, 0), trolley.pos, glm::vec3(0, 1, 0));
    }
    else {
        camera->Set(glm::vec3(0, 20, 40), glm::vec3(0, 1, 0), glm::vec3(0, 1, 0));
    }

    // Render progress bar when repairing
    if (inRepair) {
        RenderProgress(trolley.pos + glm::vec3(0, 3, 0), repairTimer / repairPeriod, glm::vec3(0, 1, 0));
    }

    // Train waiting on broken rail
    if (!train.isMoving && !train.inStation) {
        // Increase timer and render progress bar
        waitTimer += deltaTimeSeconds;
        RenderProgress(train.pos + glm::vec3(0, 2, 0), waitTimer / waitPeriod, glm::vec3(1, 0, 0));
        // End game
        if (waitTimer >= waitPeriod) {
            waitTimer = 0;
            game_state = 1;
        }
    }
    else {
        waitTimer = 0;
    }

    // End game if 15 rails are broken at the same time
    if (brokeCount > 15) {
        game_state = 1;
    }

    // Break random rail from the list at a certain interval
    breakTimer += deltaTimeSeconds;
    if (breakTimer >= breakPeriod) {
        breakTimer -= breakPeriod;
        int index = rand() % railList.size();
        Rail* iter = railList[index];
        // Don't break already broken rails or station rails
        while (iter->isBroken || iter == centralstation || 
            iter == slowstation || iter == faststation ||
            iter == centralstation->next || iter == slowstation->next ||
            iter == faststation->next) {
            iter = iter->next;
        }
        iter->isBroken = true;
        brokeCount++;
    }

    // Render UI
    std::string loops_done = "LOOP: " + to_string(loops);
    textRenderer->RenderText(loops_done, 10, 10, 0.6f, glm::vec3(0.0f, 1.0f, 0.0f));
    std::string damaged = "DAMAGED RAILS: " + to_string(brokeCount);
    textRenderer->RenderText(damaged, 10, 50, 0.6f, glm::vec3(0.0f, 1.0f, 0.0f));
    std::string train_speed = to_string(train.speed);
    train_speed.resize(3);
    std::string train_stats = "TRAIN SPEED: " + train_speed + " MPH";
    textRenderer->RenderText(train_stats, 10, 90, 0.6f, glm::vec3(0.0f, 1.0f, 0.0f));

    // Train pauses at stations
    if (train.inStation) {
        stationTimer += deltaTimeSeconds;
        RenderProgress(train.pos + glm::vec3(0, 2, 0), stationTimer / stationPeriod, glm::vec3(0.3f, 0.5f, 1));
        if (stationTimer >= stationPeriod) {
            stationTimer -= stationPeriod;
            train.isMoving = true;
            train.inStation = false;
        }
    }

    // Train movement
    if (train.rail && train.isMoving)
    {
        // Increase progress on current rail
        train.progress += deltaTimeSeconds * train.speed;

        if (train.progress >= 1.0f)
        {
            train.progress = 0;
            // When it reaches central station
            if (train.rail == centralstation) {
                // Increment loop
                loops += 1;
                train.inStation = true;
                train.isMoving = false;
                car1.progress = 1;
                // Depending on loop, increase difficulty
                if (loops == 5) {
                    breakPeriod = 7;
                    repairPeriod = 1.5;
                }
                if (loops == 10) {
                    repairPeriod = 2;
                    waitPeriod = 7;
                }
                if (loops == 20) {
                    breakPeriod = 5;
                }
                if (loops == 30) {
                    waitPeriod = 5;
                    repairPeriod = 2.5;
                }
                if (loops == 40) {
                    repairPeriod = 3;
                }
                if (loops == 50) {
                    waitPeriod = 1;
                }
            }
            // Increase speed on faststation
            if (train.rail == faststation) {
                train.inStation = true;
                train.isMoving = false;
                car1.progress = 1;
                train.speed += 0.2f;
                car1.speed += 0.2f;
            }
            // Decrease speed on slow station
            if (train.rail == slowstation) {
                train.inStation = true;
                train.isMoving = false;
                car1.progress = 1;
                train.speed -= 0.2f;
                car1.speed -= 0.2f;
            }
            // At each intersection, choose random path
            if (train.rail->right != nullptr) {
                if (rand() % 2 == 0) {
                    if (train.rail->next->isBroken) {
                        train.isMoving = false;
                    }
                    train.rail = train.rail->next;
                }
                else {
                    if (train.rail->right->isBroken) {
                        train.isMoving = false;
                    }
                    train.rail = train.rail->right;
                    car1.turn = 1;
                }
            }
            else {
                if (train.rail->next->isBroken) {
                    train.isMoving = false;
                }
                train.rail = train.rail->next;
            }
        }

        // Interpolate position
        glm::vec3 start = train.rail->startPos;
        glm::vec3 end = train.rail->endPos;
        train.pos = glm::mix(start, end, train.progress);
        train.pos.y = 0.8f;
    }

    // Car moves similarly to train, 1 rail behind
    if (car1.rail && train.isMoving) {
        car1.progress += deltaTimeSeconds * car1.speed;

        if (car1.progress >= 1.0f) {
            car1.progress = 0;
            // Make sure car turns right if the train also does
            if (car1.rail->right != nullptr && car1.turn == 1) {
                car1.turn = 0;
                car1.rail = car1.rail->right;
            }
            else {
                car1.rail = car1.rail->next;
            }
        }
        glm::vec3 start = car1.rail->startPos;
        glm::vec3 end = car1.rail->endPos;
        car1.pos = glm::mix(start, end, car1.progress);
        car1.pos.y = 0.8f;
    }

    // Trolley movement, controlled by player
    if (trolley.rail) {
        if (trolley.progress >= 1.0f) {
            trolley.progress = 0;
            // Trolley changes path depending on the 2 switches
            if (switch1 && trolley.rail->right != nullptr && trolley.rail->dir.x == 0) {
                trolley.rail = trolley.rail->right;
            }
            else if (switch2 && trolley.rail->right != nullptr && trolley.rail->dir.z == 0) {
                trolley.rail = trolley.rail->right;
            }
            else {
                trolley.rail = trolley.rail->next;
            }
        }

        glm::vec3 start = trolley.rail->startPos;
        glm::vec3 end = trolley.rail->endPos;
        trolley.pos = glm::mix(start, end, trolley.progress);
        trolley.pos.y = 0.8f;
    }

    // Terrain

    // Grass
    glm::mat4 planeMatrix = glm::mat4(1);
    planeMatrix = glm::translate(planeMatrix, glm::vec3(0, 0, 0));
    RenderMesh(meshes["plane"], shaders["TrainShader"], planeMatrix, glm::vec3(0.6f, 1, 0.2f));

    // Mountain
    planeMatrix = glm::mat4(1);
    planeMatrix = glm::translate(planeMatrix, glm::vec3(-16, 0.05f, -16));
    planeMatrix = glm::scale(planeMatrix, glm::vec3(0.25f, 1, 0.25f));
    RenderMesh(meshes["plane"], shaders["TrainShader"], planeMatrix, glm::vec3(0.8f, 0.5f, 0));

    planeMatrix = glm::mat4(1);
    planeMatrix = glm::translate(planeMatrix, glm::vec3(-14, 0.05f, -14));
    planeMatrix = glm::scale(planeMatrix, glm::vec3(8, 5, 8));
    RenderMesh(meshes["box"], shaders["TrainShader"], planeMatrix, glm::vec3(0.8f, 0.5f, 0));

    planeMatrix = glm::mat4(1);
    planeMatrix = glm::translate(planeMatrix, glm::vec3(-22, 0.05f, -16));
    planeMatrix = glm::scale(planeMatrix, glm::vec3(1, 5, 12));
    RenderMesh(meshes["box"], shaders["TrainShader"], planeMatrix, glm::vec3(0.8f, 0.5f, 0));

    planeMatrix = glm::mat4(1);
    planeMatrix = glm::translate(planeMatrix, glm::vec3(-16, 0.05f, -22));
    planeMatrix = glm::scale(planeMatrix, glm::vec3(12, 5, 1));
    RenderMesh(meshes["box"], shaders["TrainShader"], planeMatrix, glm::vec3(0.8f, 0.5f, 0));

    planeMatrix = glm::mat4(1);
    planeMatrix = glm::translate(planeMatrix, glm::vec3(-16, 2.55f, -16));
    planeMatrix = glm::scale(planeMatrix, glm::vec3(0.25f, 1, 0.25f));
    RenderMesh(meshes["plane"], shaders["TrainShader"], planeMatrix, glm::vec3(0.8f, 0.5f, 0));

    // River
    planeMatrix = glm::mat4(1);
    planeMatrix = glm::translate(planeMatrix, glm::vec3(0, 0.05f, 12.5f));
    planeMatrix = glm::scale(planeMatrix, glm::vec3(1.0f, 1, 0.04f));
    RenderMesh(meshes["plane"], shaders["TrainShader"], planeMatrix, glm::vec3(0.2f, 1, 1));

    planeMatrix = glm::mat4(1);
    planeMatrix = glm::translate(planeMatrix, glm::vec3(12.5f, 0.05f, -6.5));
    planeMatrix = glm::scale(planeMatrix, glm::vec3(0.04f, 1, 0.74f));
    RenderMesh(meshes["plane"], shaders["TrainShader"], planeMatrix, glm::vec3(0.2f, 1, 1));

    // Render railroad
    RenderRail();
    
   

    // Train (locomotive)
    glm::mat4 trainMatrix = glm::mat4(1);
    trainMatrix = glm::translate(trainMatrix, train.pos);
    RotateObject(trainMatrix, train);
    glm::vec3 baseScale = glm::vec3(4, 0.1, 1);
    // Base
    {
        glm::mat4 modelMatrix = trainMatrix;
        modelMatrix = glm::scale(modelMatrix, baseScale);

        RenderMesh(meshes["box"], shaders["TrainShader"], modelMatrix, glm::vec3(0.8f, 0.8f, 0));
    }
    // Chamber
    {
        glm::mat4 modelMatrix = trainMatrix;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(-1.5, 0.55f, 0));

        RenderMesh(meshes["box"], shaders["TrainShader"], modelMatrix, glm::vec3(0, 0.8f, 0));
    }
    // Engine
    {
        glm::mat4 modelMatrix = trainMatrix;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, 0.30f, 0));
        modelMatrix = glm::rotate(modelMatrix, glm::radians(90.0f), glm::vec3(0, 0, 1));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(1.2f, 2, 1.2f));
        RenderMesh(meshes["cylinder"], shaders["TrainShader"], modelMatrix, glm::vec3(0, 0, 0.8f));
    }

    // Wheels
    float wheel_x = -1.5f;
    float wheelRadius = 0.5f;
    float wheelSpin = train.progress * glm::length(train.rail->endPos - train.rail->startPos) / wheelRadius;
    for (int i = 0; i < 7; ++i) {
        {
            glm::mat4 modelMatrix = trainMatrix;
            modelMatrix = glm::translate(modelMatrix, glm::vec3(wheel_x, -0.3f, 0.3f));
            modelMatrix = glm::rotate(modelMatrix, glm::radians(90.0f), glm::vec3(1, 0, 0));
            modelMatrix = glm::rotate(modelMatrix, wheelSpin, glm::vec3(0, 1, 0));
            modelMatrix = glm::scale(modelMatrix, glm::vec3(1.2f, 0.2f, 1.2f));
            RenderMesh(meshes["cylinder"], shaders["TrainShader"], modelMatrix, glm::vec3(0.8f, 0, 0));
        }
        {
            glm::mat4 modelMatrix = trainMatrix;
            modelMatrix = glm::translate(modelMatrix, glm::vec3(wheel_x, -0.3f, -0.3f));
            modelMatrix = glm::rotate(modelMatrix, glm::radians(90.0f), glm::vec3(1, 0, 0));
            modelMatrix = glm::rotate(modelMatrix, wheelSpin, glm::vec3(0, 1, 0));
            modelMatrix = glm::scale(modelMatrix, glm::vec3(1.2f, 0.2f, 1.2f));
            RenderMesh(meshes["cylinder"], shaders["TrainShader"], modelMatrix, glm::vec3(0.8f, 0, 0));
        }
        wheel_x += 0.5f;
    }

    // Car
    glm::mat4 carMatrix = glm::mat4(1);
    carMatrix = glm::translate(carMatrix, car1.pos);
    RotateObject(carMatrix, car1);
    // Base
    {
        glm::mat4 modelMatrix = carMatrix;
        modelMatrix = glm::scale(modelMatrix, baseScale);

        RenderMesh(meshes["box"], shaders["TrainShader"], modelMatrix, glm::vec3(0.8f, 0.8f, 0));
    }
    // Chamber
    {
        glm::mat4 modelMatrix = carMatrix;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, 0.55f, 0));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(4, 1, 1));

        RenderMesh(meshes["box"], shaders["TrainShader"], modelMatrix, glm::vec3(0, 0.8f, 0));
    }

    // Wheels
    wheel_x = -1.5f;
    for (int i = 0; i < 2; ++i) {
        {
            glm::mat4 modelMatrix = carMatrix;
            modelMatrix = glm::translate(modelMatrix, glm::vec3(wheel_x, -0.3f, 0.3f));
            modelMatrix = glm::rotate(modelMatrix, glm::radians(90.0f), glm::vec3(1, 0, 0));
            modelMatrix = glm::rotate(modelMatrix, wheelSpin, glm::vec3(0, 1, 0));
            modelMatrix = glm::scale(modelMatrix, glm::vec3(1.2f, 0.2f, 1.2f));
            RenderMesh(meshes["cylinder"], shaders["TrainShader"], modelMatrix, glm::vec3(0.8f, 0, 0));
        }
        {
            glm::mat4 modelMatrix = carMatrix;
            modelMatrix = glm::translate(modelMatrix, glm::vec3(wheel_x, -0.3f, -0.3f));
            modelMatrix = glm::rotate(modelMatrix, glm::radians(90.0f), glm::vec3(1, 0, 0));
            modelMatrix = glm::rotate(modelMatrix, wheelSpin, glm::vec3(0, 1, 0));
            modelMatrix = glm::scale(modelMatrix, glm::vec3(1.2f, 0.2f, 1.2f));
            RenderMesh(meshes["cylinder"], shaders["TrainShader"], modelMatrix, glm::vec3(0.8f, 0, 0));
        }
        wheel_x += 3;
    }

    // Trolley
    glm::mat4 trolleyMatrix = glm::mat4(1);
    trolleyMatrix = glm::translate(trolleyMatrix, trolley.pos);
    RotateObject(trolleyMatrix, trolley);
    // Base
    {
        glm::mat4 modelMatrix = trolleyMatrix;
        modelMatrix = glm::scale(modelMatrix, glm::vec3(2, 0.1, 1));

        RenderMesh(meshes["box"], shaders["TrainShader"], modelMatrix, glm::vec3(1, 0.6f, 0));
    }
    // Bar
    {
        glm::mat4 modelMatrix = trolleyMatrix;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, 0.3f, 0));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.2f, 0.5f, 0.2f));

        RenderMesh(meshes["box"], shaders["TrainShader"], modelMatrix, glm::vec3(1, 0.6f, 0));
    }
    // Lever
    {
        glm::mat4 modelMatrix = trolleyMatrix;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, 0.7f, 0));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.3f, 0.5f, 0.3f));

        RenderMesh(meshes["cylinder"], shaders["TrainShader"], modelMatrix, glm::vec3(0.3f, 0.3f, 0.3f));
    }
    // Move lever when trolley is moving
    {
        if (trolley.isMoving) {
            lever_angle += lever_movement * deltaTimeSeconds;
        }
        if (lever_angle >= 110.f) {
            lever_angle = 110.f;
            lever_movement *= -1;
        }
        if (lever_angle <= 70.f) {
            lever_angle = 70.f;
            lever_movement *= -1;
        }
        glm::mat4 modelMatrix = trolleyMatrix;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, 1.f, 0));
        modelMatrix = glm::rotate(modelMatrix, glm::radians(lever_angle), glm::vec3(0, 0, 1));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.3f, 0.8f, 0.3f));
        RenderMesh(meshes["cylinder"], shaders["TrainShader"], modelMatrix, glm::vec3(0.3f, 0.3f, 0.3f));

        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, -0.70, 0));
        modelMatrix = glm::rotate(modelMatrix, glm::radians(90.0f), glm::vec3(1, 0, 0));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.8f, 1, 0.3f));
        RenderMesh(meshes["cylinder"], shaders["TrainShader"], modelMatrix, glm::vec3(0, 0.8f, 0));

        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, 0, -4.6));
        RenderMesh(meshes["cylinder"], shaders["TrainShader"], modelMatrix, glm::vec3(0, 0.8f, 0));
    }

    // Wheels
    wheel_x = -0.5f;
    for (int i = 0; i < 2; ++i) {
        {
            glm::mat4 modelMatrix = trolleyMatrix;
            modelMatrix = glm::translate(modelMatrix, glm::vec3(wheel_x, -0.3f, 0.3f));
            modelMatrix = glm::rotate(modelMatrix, glm::radians(90.0f), glm::vec3(1, 0, 0));
            modelMatrix = glm::rotate(modelMatrix, wheelSpin, glm::vec3(0, 1, 0));
            modelMatrix = glm::scale(modelMatrix, glm::vec3(1.2f, 0.2f, 1.2f));
            RenderMesh(meshes["cylinder"], shaders["TrainShader"], modelMatrix, glm::vec3(0.3f, 0.3f, 0.3f));
        }
        {
            glm::mat4 modelMatrix = trolleyMatrix;
            modelMatrix = glm::translate(modelMatrix, glm::vec3(wheel_x, -0.3f, -0.3f));
            modelMatrix = glm::rotate(modelMatrix, glm::radians(90.0f), glm::vec3(1, 0, 0));
            modelMatrix = glm::rotate(modelMatrix, wheelSpin, glm::vec3(0, 1, 0));
            modelMatrix = glm::scale(modelMatrix, glm::vec3(1.2f, 0.2f, 1.2f));
            RenderMesh(meshes["cylinder"], shaders["TrainShader"], modelMatrix, glm::vec3(0.3f, 0.3f, 0.3f));
        }
        wheel_x += 1;
    }

    // Stations
    
    // Central station
    {
        glm::mat4 stationMatrix = glm::mat4(1);
        stationMatrix = glm::translate(stationMatrix, centralstation->endPos + glm::vec3(0, 0.75f, -2));
        stationMatrix = glm::scale(stationMatrix, glm::vec3(4, 2, 2));
        RenderMesh(meshes["box"], shaders["TrainShader"], stationMatrix, glm::vec3(0.9f, 0.9f, 0.9f));

        stationMatrix = glm::translate(stationMatrix, glm::vec3(1.25f, -0.5f, 0));
        stationMatrix = glm::scale(stationMatrix, glm::vec3(1.5f, 0.5f, 1));
        RenderMesh(meshes["box"], shaders["TrainShader"], stationMatrix, glm::vec3(0.5f, 0, 0));

        glm::mat4 roofMatrix = glm::mat4(1);
        roofMatrix = glm::translate(roofMatrix, centralstation->endPos + glm::vec3(0, 1.75f, -2));
        roofMatrix = glm::rotate(roofMatrix, glm::radians(90.0f), glm::vec3(0, 0, 1));
        roofMatrix = glm::scale(roofMatrix, glm::vec3(3.5f, 3, 5));
        RenderMesh(meshes["cylinder"], shaders["TrainShader"], roofMatrix, glm::vec3(0.5f, 0, 0));
        
    }
    // Fast station
    {
        glm::mat4 stationMatrix = glm::mat4(1);
        stationMatrix = glm::translate(stationMatrix, faststation->endPos + glm::vec3(0, 0.75f, -2));
        stationMatrix = glm::scale(stationMatrix, glm::vec3(4, 2, 2));
        RenderMesh(meshes["box"], shaders["TrainShader"], stationMatrix, glm::vec3(0.9f, 0.9f, 0));

        stationMatrix = glm::translate(stationMatrix, glm::vec3(-1.25f, -0.5f, 0));
        stationMatrix = glm::scale(stationMatrix, glm::vec3(1.5f, 0.5f, 1));
        RenderMesh(meshes["box"], shaders["TrainShader"], stationMatrix, glm::vec3(0, 0, 0.5f));

        glm::mat4 roofMatrix = glm::mat4(1);
        roofMatrix = glm::translate(roofMatrix, faststation->endPos + glm::vec3(0, 1.75f, -2));
        roofMatrix = glm::rotate(roofMatrix, glm::radians(90.0f), glm::vec3(0, 0, 1));
        roofMatrix = glm::scale(roofMatrix, glm::vec3(3.5f, 3, 5));
        RenderMesh(meshes["cylinder"], shaders["TrainShader"], roofMatrix, glm::vec3(0, 0, 0.5f));
    }
    // Slow station
    {
        glm::mat4 stationMatrix = glm::mat4(1);
        stationMatrix = glm::translate(stationMatrix, slowstation->endPos + glm::vec3(0, 0.75f, -2));
        stationMatrix = glm::scale(stationMatrix, glm::vec3(4, 2, 2));
        RenderMesh(meshes["box"], shaders["TrainShader"], stationMatrix, glm::vec3(0.9f, 0.5f, 0));

        stationMatrix = glm::translate(stationMatrix, glm::vec3(-1.25f, -0.5f, 0));
        stationMatrix = glm::scale(stationMatrix, glm::vec3(1.5f, 0.5f, 1));
        RenderMesh(meshes["box"], shaders["TrainShader"], stationMatrix, glm::vec3(0, 0.5f, 0));

        glm::mat4 roofMatrix = glm::mat4(1);
        roofMatrix = glm::translate(roofMatrix, slowstation->endPos + glm::vec3(0, 1.75f, -2));
        roofMatrix = glm::rotate(roofMatrix, glm::radians(90.0f), glm::vec3(0, 0, 1));
        roofMatrix = glm::scale(roofMatrix, glm::vec3(3.5f, 3, 5));
        RenderMesh(meshes["cylinder"], shaders["TrainShader"], roofMatrix, glm::vec3(0, 0.5f, 0));
    }

    // Switches
    {
        glm::mat4 switchMatrix = glm::mat4(1);
        switchMatrix = glm::translate(switchMatrix, switchrail1->endPos + glm::vec3(-1, 1, 0));
        switchMatrix = glm::scale(switchMatrix, glm::vec3(1, 2, 1));
        RenderMesh(meshes["cylinder"], shaders["TrainShader"], switchMatrix, glm::vec3(0.3f, 0.3f, 0.3f));

        switchMatrix = glm::mat4(1);
        switchMatrix = glm::translate(switchMatrix, switchrail1->endPos + glm::vec3(-1, 2.5f, 0));
        // Rotate arrow (cone) based on direction
        if (switch1) {
            switchMatrix = glm::translate(switchMatrix, glm::vec3(0.2f, -0.2f, 0));
            switchMatrix = glm::rotate(switchMatrix, glm::radians(-90.0f), glm::vec3(0, 0, 1));
        }
        switchMatrix = glm::scale(switchMatrix, glm::vec3(0.4f, 0.6f, 0.4f));
        RenderMesh(meshes["cone"], shaders["TrainShader"], switchMatrix, glm::vec3(1, 0, 0));
    }

    {
        glm::mat4 switchMatrix = glm::mat4(1);
        switchMatrix = glm::translate(switchMatrix, switchrail2->startPos + glm::vec3(3, 1, 1));
        switchMatrix = glm::scale(switchMatrix, glm::vec3(1, 2, 1));
        RenderMesh(meshes["cylinder"], shaders["TrainShader"], switchMatrix, glm::vec3(0.3f, 0.3f, 0.3f));

        switchMatrix = glm::mat4(1);
        switchMatrix = glm::translate(switchMatrix, switchrail2->startPos + glm::vec3(3, 2.5f, 1));
        // Rotate arrow (cone) based on direction
        if (switch2) {
            switchMatrix = glm::translate(switchMatrix, glm::vec3(0, -0.2f, 0.2f));
            switchMatrix = glm::rotate(switchMatrix, glm::radians(90.0f), glm::vec3(1, 0, 0));
        }
        else {
            switchMatrix = glm::translate(switchMatrix, glm::vec3(0.2f, -0.2f, 0));
            switchMatrix = glm::rotate(switchMatrix, glm::radians(-90.0f), glm::vec3(0, 0, 1));
        }
        switchMatrix = glm::scale(switchMatrix, glm::vec3(0.4f, 0.6f, 0.4f));
        RenderMesh(meshes["cone"], shaders["TrainShader"], switchMatrix, glm::vec3(1, 0, 0));
    }

    if (renderCameraTarget)
    {
        glm::mat4 modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, camera->GetTargetPosition());
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.1f));
        RenderMesh(meshes["sphere"], shaders["TrainShader"], modelMatrix, glm::vec3(0, 0, 0));
    }
}

// Game over UI
void Tema2::GameOver(float deltaTimeSeconds) {
    camera->Set(glm::vec3(0, 20, 40), glm::vec3(0, 1, 0), glm::vec3(0, 1, 0));
    glm::mat4 screenMatrix = glm::mat4(1);
    screenMatrix = glm::scale(screenMatrix, glm::vec3(60, 70, 60));
    RenderMesh(meshes["box"], shaders["TrainShader"], screenMatrix, glm::vec3(0, 0, 0));
    textRenderer->RenderText("GAME OVER!", 500, 200, 1, glm::vec3(0.8f, 0.0f, 0.0f));
    std::string scoretext = "LOOPS: " + to_string(loops);
    textRenderer->RenderText(scoretext, 575, 275, 0.5f, glm::vec3(0.0f, 1.0f, 0.0f));
    textRenderer->RenderText("Press ESCAPE to exit the game", 300, 600, 0.8f, glm::vec3(0.0f, 0.2f, 0.0f));
}

void Tema2::FrameEnd()
{
    //DrawCoordinateSystem(camera->GetViewMatrix(), projectionMatrix);
    if (game_state == 0) {
        Minimap();
    }
}

void Tema2::Minimap()
{
    glm::ivec2 res = window->GetResolution();

    // Small viewport
    glViewport(res.x - 250, res.y - 250, 220, 220);

    glClear(GL_DEPTH_BUFFER_BIT);

    // Save old camera
    auto* oldCamera = camera;
    auto oldProjection = projectionMatrix;

    camera = minimap;
    projectionMatrix = projectionMinimap;

    // Terrain
    glm::mat4 planeMatrix = glm::mat4(1);
    planeMatrix = glm::translate(planeMatrix, glm::vec3(0, 0, 0));
    RenderMesh(meshes["plane"], shaders["TrainShader"], planeMatrix, glm::vec3(0.6f, 1, 0.2f));

    planeMatrix = glm::mat4(1);
    planeMatrix = glm::translate(planeMatrix, glm::vec3(-16, 0.05f, -16));
    planeMatrix = glm::scale(planeMatrix, glm::vec3(0.25f, 1, 0.25f));
    RenderMesh(meshes["plane"], shaders["TrainShader"], planeMatrix, glm::vec3(0.8f, 0.5f, 0));

    planeMatrix = glm::mat4(1);
    planeMatrix = glm::translate(planeMatrix, glm::vec3(0, 0.05f, 12.5f));
    planeMatrix = glm::scale(planeMatrix, glm::vec3(1.0f, 1, 0.04f));
    RenderMesh(meshes["plane"], shaders["TrainShader"], planeMatrix, glm::vec3(0.2f, 1, 1));

    planeMatrix = glm::mat4(1);
    planeMatrix = glm::translate(planeMatrix, glm::vec3(12.5f, 0.05f, -6.5));
    planeMatrix = glm::scale(planeMatrix, glm::vec3(0.04f, 1, 0.74f));
    RenderMesh(meshes["plane"], shaders["TrainShader"], planeMatrix, glm::vec3(0.2f, 1, 1));

    // Rails
    RenderRail();

    // Stations
    glm::mat4 stationMatrix = glm::mat4(1);
    stationMatrix = glm::translate(stationMatrix, centralstation->endPos + glm::vec3(0, 0.75f, -2));
    stationMatrix = glm::scale(stationMatrix, glm::vec3(4, 1, 2));
    RenderMesh(meshes["box"], shaders["TrainShader"], stationMatrix, glm::vec3(0.5f, 0, 0));

    stationMatrix = glm::mat4(1);
    stationMatrix = glm::translate(stationMatrix, slowstation->endPos + glm::vec3(0, 0.75f, -2));
    stationMatrix = glm::scale(stationMatrix, glm::vec3(4, 1, 2));
    RenderMesh(meshes["box"], shaders["TrainShader"], stationMatrix, glm::vec3(0, 0.5f, 0));

    stationMatrix = glm::mat4(1);
    stationMatrix = glm::translate(stationMatrix, faststation->endPos + glm::vec3(0, 0.75f, -2));
    stationMatrix = glm::scale(stationMatrix, glm::vec3(4, 1, 2));
    RenderMesh(meshes["box"], shaders["TrainShader"], stationMatrix, glm::vec3(0, 0, 0.5f));

    // Train
    glm::mat4 trainMatrix = glm::mat4(1);
    trainMatrix = glm::translate(trainMatrix, train.pos);
    RotateObject(trainMatrix, train);
    trainMatrix = glm::scale(trainMatrix, glm::vec3(4, 1, 2));
    RenderMesh(meshes["box"], shaders["TrainShader"], trainMatrix, glm::vec3(1, 1, 0));

    // Trolleys
    trainMatrix = glm::mat4(1);
    trainMatrix = glm::translate(trainMatrix, trolley.pos);
    RotateObject(trainMatrix, trolley);
    trainMatrix = glm::scale(trainMatrix, glm::vec3(2, 1, 2));
    RenderMesh(meshes["box"], shaders["TrainShader"], trainMatrix, glm::vec3(1, 0.6f, 0));

    // Restore
    camera = oldCamera;
    projectionMatrix = oldProjection;

    // Restore full viewport
    glViewport(0, 0, res.x, res.y);
}



void Tema2::RenderMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, glm::vec3 color)
{
    if (!mesh || !shader || !shader->program)
        return;

    shader->Use();
    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(camera->GetViewMatrix()));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    int colorLoc = glGetUniformLocation(shader->program, "object_color");
    glUniform3f(colorLoc, color.x, color.y, color.z);

    mesh->Render();
}


/*
 *  These are callback functions. To find more about callbacks and
 *  how they behave, see `input_controller.h`.
 */


void Tema2::OnInputUpdate(float deltaTime, int mods)
{
    // Move trolley
    if (window->KeyHold(GLFW_KEY_SPACE) && !trolley.rail->isBroken) {
        trolley.progress += deltaTime * trolley.speed;
        trolley.isMoving = true;
    }
    else {
        trolley.isMoving = false;
    }
    // Repair rail
    if (window->KeyHold(GLFW_KEY_R) && trolley.rail->isBroken) {
        repairTimer += deltaTime;
        inRepair = true;
        if (repairTimer >= repairPeriod) {
            repairTimer = 0;
            trolley.rail->isBroken = false;
            brokeCount--;
            if (train.rail == trolley.rail) {
                train.isMoving = true;
            }
            inRepair = false;
        }
    }

}


void Tema2::OnKeyPress(int key, int mods)
{
    // Switch 1
    if (key == GLFW_KEY_1) {
        switch1 = !switch1;
    }
    // Switch 2
    if (key == GLFW_KEY_2) {
        switch2 = !switch2;
    }
    // Change both switches
    if (key == GLFW_KEY_0) {
        switch2 = !switch2;
        switch1 = !switch1;
    }
    // Change pov
    if (key == GLFW_KEY_T) {
        trolley_pov = !trolley_pov;
    }
    // Exit game
    if (game_state == 1 && key == GLFW_KEY_ESCAPE) {
        exit(0);
    }

}


void Tema2::OnKeyRelease(int key, int mods)
{
    // Add key release event
}


void Tema2::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event

    if (window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT))
    {
        float sensivityOX = 0.001f;
        float sensivityOY = 0.001f;

        if (window->GetSpecialKeyState() == 0) {
            renderCameraTarget = false;
            camera->RotateFirstPerson_OY(-deltaX * sensivityOX);
            camera->RotateFirstPerson_OX(-deltaY * sensivityOY);

        }

        if (window->GetSpecialKeyState() & GLFW_MOD_CONTROL) {
            renderCameraTarget = true;
            camera->RotateThirdPerson_OY(-deltaX * sensivityOX);
            camera->RotateThirdPerson_OX(-deltaY * sensivityOY);

        }
    }
}


void Tema2::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button press event
}


void Tema2::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button release event
}


void Tema2::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void Tema2::OnWindowResize(int width, int height)
{
}
