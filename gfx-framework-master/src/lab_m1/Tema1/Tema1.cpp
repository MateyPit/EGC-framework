#include "lab_m1/Tema1/Tema1.h"

#include <vector>
#include <iostream>
#include <string>
#include <algorithm>

#include "lab_m1/Tema1/transform2D.h"
#include "lab_m1/Tema1/creator.h"

using namespace std;
using namespace m1;



Tema1::Tema1()
{
}


Tema1::~Tema1()
{
}

void Tema1::Init() 
{
    auto camera = GetSceneCamera();
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);
    glm::ivec2 resolution = window->GetResolution();
    std::string projectPath = PATH_JOIN(window->props.selfDir, "");
    textRenderer = new gfxc::TextRenderer(projectPath, window->GetResolution().x, window->GetResolution().y);
    textRenderer->Load(PATH_JOIN(projectPath, RESOURCE_PATH::FONTS, "Hack-Bold.ttf"), 48);

    logicSpace.x = 0;       // logic x
    logicSpace.y = 0;       // logic y
    logicSpace.width = 0;   // logic width
    logicSpace.height = 108;  // logic height
    ship.movement = 0;
    ship.speed = 45;
    ball.velocity.x = 0.7f;
    ball.velocity.y = 0.7f;
    ball.speed = 35;
    ball.isCreated = false;
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 10; ++j) {
            blocks.grid[i][j] = i + 1;
            blocks.scale[i][j] = 1;
        }
    }
    score = 0;
    lives = 3;
    shake = false;
    shake_timer = 0;
    
    Mesh* rect_red = creator::CreateRectangle("rect_red", glm::vec3(0, 0, 0), 1, 1, glm::vec3(1, 0, 0));
    AddMeshToList(rect_red);

    Mesh* rect_blue = creator::CreateRectangle("rect_blue", glm::vec3(0, 0, 0), 1, 1, glm::vec3(0, 0, 1));
    AddMeshToList(rect_blue);

    Mesh* rect_blue_full = creator::CreateRectangle("rect_blue_full", glm::vec3(0, 0, 0), 1, 1, glm::vec3(0, 0, 1), true);
    AddMeshToList(rect_blue_full);

    Mesh* rect_red_full = creator::CreateRectangle("rect_red_full", glm::vec3(0, 0, 0), 1, 1, glm::vec3(0.7f, 0, 0), true);
    AddMeshToList(rect_red_full);

    Mesh* rect_green_1 = creator::CreateRectangle("rect_green_1", glm::vec3(0, 0, 0), 1, 1, glm::vec3(0.6f, 1, 0.8f), true);
    AddMeshToList(rect_green_1);

    Mesh* rect_green_2 = creator::CreateRectangle("rect_green_2", glm::vec3(0, 0, 0), 1, 1, glm::vec3(0.3f, 0.7f, 0.5f), true);
    AddMeshToList(rect_green_2);

    Mesh* rect_green_3 = creator::CreateRectangle("rect_green_3", glm::vec3(0, 0, 0), 1, 1, glm::vec3(0.2f, 0.8f, 0.2f), true);
    AddMeshToList(rect_green_3);

    Mesh* rect_green_4 = creator::CreateRectangle("rect_green_4", glm::vec3(0, 0, 0), 1, 1, glm::vec3(0.2f, 0.5f, 0.2f), true);
    AddMeshToList(rect_green_4);

    Mesh* rect_green_5 = creator::CreateRectangle("rect_green_5", glm::vec3(0, 0, 0), 1, 1, glm::vec3(0, 0.4f, 0), true);
    AddMeshToList(rect_green_5);

    Mesh* orange_rect = creator::CreateRectangle("orange_rect", glm::vec3(0, 0, 0), 1, 1, glm::vec3(0.7f, 0.6f, 0.2f), true);
    AddMeshToList(orange_rect);
    

    Mesh* check_sq = creator::CreateRectangle("check_sq", glm::vec3(0, 0, 0), 1, 1, glm::vec3(0, 1, 0), true);
    AddMeshToList(check_sq);

    Mesh* start = creator::CreateStart("start", glm::vec3(0, 0, 0), 1, 1, glm::vec3(0, 1, 0));
    AddMeshToList(start);
    Mesh* start_red = creator::CreateStart("start_red", glm::vec3(0, 0, 0), 1, 1, glm::vec3(1, 0, 0));
    AddMeshToList(start_red);

    Mesh* piece1 = creator::CreateRectangle("piece1", glm::vec3(0, 0, 0), 1, 1, glm::vec3(0.66f, 0.66f, 0.66f), true);
    AddMeshToList(piece1);

    Mesh* piece2 = creator::CreateEngine("piece2", glm::vec3(0, 0, 0), 1, 1);
    AddMeshToList(piece2);

    Mesh* piece3 = creator::CreateCannon("piece3", glm::vec3(0, 0, 0), 1, 1);
    AddMeshToList(piece3);

    Mesh* piece4 = creator::CreateBumper("piece4", glm::vec3(0, 0, 0), 1, 1);
    AddMeshToList(piece4);

    Mesh* ball = creator::CreateCircle("ball", glm::vec3(0, 0, 0), 1, glm::vec3(1, 0.6f, 0.2f));
    AddMeshToList(ball);

    Mesh* barrier = creator::CreateLine("barrier", glm::vec3(0, 1, 0), glm::vec3(1, 1, 0), glm::vec3(1, 0.6f, 0.2f));
    AddMeshToList(barrier);

    Mesh* power_speed = creator::CreateCircle("power_speed", glm::vec3(0, 0, 0), 1, glm::vec3(0, 1, 0));
    AddMeshToList(power_speed);


}


// Uniform 2D visualization matrix (same scale factor on x and y axes)
glm::mat3 Tema1::VisualizationTransf2DUnif(const LogicSpace& logicSpace, const ViewportSpace& viewSpace)
{
    float sx, sy, tx, ty, smin;
    sx = viewSpace.width / logicSpace.width;
    sy = viewSpace.height / logicSpace.height;
    if (sx < sy)
        smin = sx;
    else
        smin = sy;
    tx = viewSpace.x - smin * logicSpace.x;
    ty = viewSpace.y - smin * logicSpace.y;
    
    
    return glm::transpose(glm::mat3(
        smin, 0.0f, tx,
        0.0f, smin, ty,
        0.0f, 0.0f, 1.0f));
}


void Tema1::SetViewportArea(const ViewportSpace& viewSpace, glm::vec3 colorColor, bool clear)
{
    glViewport(viewSpace.x, viewSpace.y, viewSpace.width, viewSpace.height);

    glEnable(GL_SCISSOR_TEST);
    glScissor(viewSpace.x, viewSpace.y, viewSpace.width, viewSpace.height);

    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(colorColor.r, colorColor.g, colorColor.b, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_SCISSOR_TEST);

    GetSceneCamera()->SetOrthographic((float)viewSpace.x, (float)(viewSpace.x + viewSpace.width), (float)viewSpace.y, (float)(viewSpace.y + viewSpace.height), 0.1f, 400);
    GetSceneCamera()->Update();
}


void Tema1::FrameStart()
{
    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}


void Tema1::Update(float deltaTimeSeconds)
{
    glm::ivec2 resolution = window->GetResolution();
    // Sets the screen area where to draw - the left half of the window
    logicSpace.width = ((float)resolution.x / (float)resolution.y) * logicSpace.height;
    static float prop = (float)resolution.x / (float)resolution.y;
    viewSpace = ViewportSpace(0, 0, resolution.x, resolution.y);
    SetViewportArea(viewSpace, glm::vec3(0), true);

    // Compute the 2D visualization matrix
    visMatrix = glm::mat3(1);
    visMatrix *= VisualizationTransf2DUnif(logicSpace, viewSpace);


    // Initialize piece 1
    p1.width = logicSpace.width * 0.036;
    p1.height = logicSpace.height * 0.064;
    p1.x = logicSpace.width / 8 - p1.width / 2;
    p1.y = logicSpace.height / 8 - p1.height / 2;

    // Initialize piece 2
    p2.width = logicSpace.width * 0.036;
    p2.height = logicSpace.height * 0.064;
    p2.x = logicSpace.width / 8 - p2.width / 2;
    p2.y = (logicSpace.height / 2) * 0.75 - p2.height * 0.25;

    // Initialize piece 3
    p3.width = logicSpace.width * 0.036;
    p3.height = logicSpace.height * 0.064;
    p3.x = logicSpace.width / 8 - p3.width / 2;
    p3.y = (logicSpace.height / 8) * 5 - p3.height * 1.5;

    // Initialize piece 4
    p4.width = logicSpace.width * 0.036;
    p4.height = logicSpace.height * 0.064;
    p4.x = logicSpace.width / 8 - p4.width / 2;
    p4.y = (logicSpace.height / 8) * 7 - p4.height;

    // Initialize grid
    grid.sq.x = logicSpace.width / 40;
    grid.sq.y = logicSpace.height / 40 * prop;
    grid.start.x = logicSpace.width * 0.30;
    grid.start.y = logicSpace.height * 0.05;
    grid.width = logicSpace.width * 0.65;
    grid.height = logicSpace.height * 0.65;
    grid.end.x = grid.start.x + grid.width - p1.width;
    grid.end.y = grid.start.y + grid.height - p1.height;

    // Initialize ship
    ship.start.x = logicSpace.width / 2;
    ship.start.y = logicSpace.height / 10;
    ship.min.x = 20;
    ship.max.x = 0;
    ship.min.y = 20;
    ship.max.y = 0;
    for (int i = 0; i < 17; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (placedPieces[i][j] > 0) {
                if (i < ship.min.x) {
                    ship.min.x = i;
                }
                if (i > ship.max.x) {
                    ship.max.x = i;
                }
                if (j < ship.min.y) {
                    ship.min.y = j;
                }
                if (j > ship.max.y) {
                    ship.max.y = j;
                }
            }
        }
    }
    ship.length = ship.max.x - ship.min.x + 1;
    ship.height = ship.max.y - ship.min.y + 1;
    ship.speed = 35 + (p2_count + 1) * 5;

    // Initalize ball
    ball.radius = p1.width / 6;
    if (!ball.isCreated) {
        ship.movement = 0;
        ball.pos.x = logicSpace.width / 2;
        ball.pos.y = logicSpace.height / 4;
        ball.velocity.x = 0.707f;
        ball.velocity.y = 0.707f;
        ball.isCreated = true;
        ball.isMoving = false;
    }
    else if (!ball.isMoving) {
        ball.pos.x = logicSpace.width / 2;
        ball.pos.y = logicSpace.height / 4;
        ship.movement = 0;
    }
    
    if (ball.isMoving) {
        ball.pos += ball.velocity * ball.speed * deltaTimeSeconds;
    }

    if (GAME_STATE == 0) {
        MainMenu(visMatrix);
    }
    else if (GAME_STATE == 1) {
        BreakOut(visMatrix, deltaTimeSeconds);
    }
    else if (GAME_STATE == 2) {
        EndScreen();
    }
}


void Tema1::FrameEnd()
{
}




void Tema1::MainMenu(glm::mat3 visMatrix)
{
    glm::ivec2 resolution = window->GetResolution();

    // Width to height ratio
    static float prop = (float)resolution.x / (float)resolution.y;
    int total_pieces = p1_count + p2_count + p3_count + p4_count + 3;

    // Spacing in grid
    float grid_space_x = (p1.width - grid.sq.x) / 2;
    float grid_space_y = (p1.height - grid.sq.y) / 2;

    // Render the frame
    modelMatrix = visMatrix * glm::mat3(1);
    modelMatrix *= transform2D::Scale(logicSpace.width, logicSpace.height);
    RenderMesh2D(meshes["rect_red"], shaders["VertexColor"], modelMatrix);
    modelMatrix *= transform2D::Translate(0.001f, 0.001f);
    RenderMesh2D(meshes["rect_red"], shaders["VertexColor"], modelMatrix);

    // Render frame for each piece
    for (int i = 0; i <= 3; ++i) {
        modelMatrix = visMatrix * transform2D::Translate(0, logicSpace.height / 4 * i);
        modelMatrix *= transform2D::Scale(logicSpace.width / 4, logicSpace.height / 4);
        RenderMesh2D(meshes["rect_red"], shaders["VertexColor"], modelMatrix);
    }

    // Render validation squares
    for (int i = 0; i < 10; ++i) {
        if (i > total_pieces) {
            modelMatrix = visMatrix * transform2D::Translate(logicSpace.width / 3.5 + (9 - i) * p1.width * 1.75, logicSpace.height * 0.85);
            modelMatrix *= transform2D::Scale(p1.width, p1.height);
            RenderMesh2D(meshes["check_sq"], shaders["VertexColor"], modelMatrix);
        }
    }

    // Render start button
    modelMatrix = visMatrix * transform2D::Translate(logicSpace.width / 3.5 + 10 * p1.width * 1.75, logicSpace.height * 0.85);
    modelMatrix *= transform2D::Scale(p1.width, p1.height);
    if (total_pieces > 9 || !ValidateShip()) {
        RenderMesh2D(meshes["start_red"], shaders["VertexColor"], modelMatrix);
        canStart = false;
    }
    else {
        RenderMesh2D(meshes["start"], shaders["VertexColor"], modelMatrix);
        canStart = true;
    }

    // Render grid frame
    modelMatrix = visMatrix * transform2D::Translate(grid.start.x, grid.start.y);
    modelMatrix *= transform2D::Scale(grid.width, grid.height);
    RenderMesh2D(meshes["rect_blue"], shaders["VertexColor"], modelMatrix);

    // Render piece 1
    modelMatrix = visMatrix * transform2D::Translate(p1.x, p1.y);
    modelMatrix *= transform2D::Scale(p1.width, p1.height);
    RenderMesh2D(meshes["piece1"], shaders["VertexColor"], modelMatrix);

    // Render piece 2 (engine)
    modelMatrix = visMatrix * transform2D::Translate(p2.x, p2.y);
    modelMatrix *= transform2D::Scale(p1.width, p1.height);
    RenderMesh2D(meshes["piece2"], shaders["VertexColor"], modelMatrix);

    // Render piece 3 (cannon)
    modelMatrix = visMatrix * transform2D::Translate(p3.x, p3.y);
    modelMatrix *= transform2D::Scale(p3.width, p3.height);
    RenderMesh2D(meshes["piece3"], shaders["VertexColor"], modelMatrix);

    // Render piece 4 (bumper)
    modelMatrix = visMatrix * transform2D::Translate(p4.x, p4.y);
    modelMatrix *= transform2D::Scale(p4.width, p4.height);
    RenderMesh2D(meshes["piece4"], shaders["VertexColor"], modelMatrix);



    // Render piece 1 copies
    for (int i = 0; i < 155; ++i) {
        if (p1_copy[i].isPlaced) {
            p1_copy[i].x = grid.start.x + grid.sq.x - grid_space_x + p1_copy[i].pos.x * p1.width;
            p1_copy[i].y = grid.start.y + grid.sq.y - grid_space_y + p1_copy[i].pos.y * p1.height;
        }
        modelMatrix = visMatrix * transform2D::Translate(p1_copy[i].x, p1_copy[i].y);
        modelMatrix *= transform2D::Scale(p1.width, p1.height);
        if (p1_copy[i].isPlaced || p1_copy[i].isSelected) {
            RenderMesh2D(meshes["piece1"], shaders["VertexColor"], modelMatrix);
        }
    }
    //Render piece 2 copies
    for (int i = 0; i < 155; ++i) {
        if (p2_copy[i].isPlaced) {
            p2_copy[i].x = grid.start.x + grid.sq.x - grid_space_x + p2_copy[i].pos.x * p2.width;
            p2_copy[i].y = grid.start.y + grid.sq.y - grid_space_y + p2_copy[i].pos.y * p2.height;
        }
        modelMatrix = visMatrix * transform2D::Translate(p2_copy[i].x, p2_copy[i].y);
        modelMatrix *= transform2D::Scale(p2.width, p2.height);
        if (p2_copy[i].isPlaced || p2_copy[i].isSelected) {
            RenderMesh2D(meshes["piece2"], shaders["VertexColor"], modelMatrix);
        }
    }

    //Render piece 3 copies
    for (int i = 0; i < 155; ++i) {
        if (p3_copy[i].isPlaced) {
            p3_copy[i].x = grid.start.x + grid.sq.x - grid_space_x + p3_copy[i].pos.x * p3.width;
            p3_copy[i].y = grid.start.y + grid.sq.y - grid_space_y + p3_copy[i].pos.y * p3.height;
        }
        modelMatrix = visMatrix * transform2D::Translate(p3_copy[i].x, p3_copy[i].y);
        modelMatrix *= transform2D::Scale(p3.width, p3.height);
        if (p3_copy[i].isPlaced || p3_copy[i].isSelected) {
            RenderMesh2D(meshes["piece3"], shaders["VertexColor"], modelMatrix);
        }
    }

    // Render piece 4 copies
    for (int i = 0; i < 155; ++i) {
        if (p4_copy[i].isPlaced) {
            p4_copy[i].x = grid.start.x + grid.sq.x - grid_space_x + p4_copy[i].pos.x * p4.width;
            p4_copy[i].y = grid.start.y + grid.sq.y - grid_space_y + p4_copy[i].pos.y * p4.height;
        }
        modelMatrix = visMatrix * transform2D::Translate(p4_copy[i].x, p4_copy[i].y);
        modelMatrix *= transform2D::Scale(p4.width, p4.height);
        if (p4_copy[i].isPlaced || p4_copy[i].isSelected) {
            RenderMesh2D(meshes["piece4"], shaders["VertexColor"], modelMatrix);
        }
    }

    // Render grid
    for (float i = grid.start.x + grid.sq.x; i <= grid.end.x; i = i + p1.width) {
        for (float j = grid.start.y + grid.sq.y; j <= grid.end.y; j = j + p1.height) {
            modelMatrix = visMatrix * transform2D::Translate(i, j);
            modelMatrix *= transform2D::Scale(grid.sq.x, grid.sq.y);
            RenderMesh2D(meshes["rect_blue_full"], shaders["VertexColor"], modelMatrix);
        }
    }
    
}

void Tema1::BreakOut(glm::mat3 visMatrix, float deltaTime) {

    // Render blocks + collisions
    glm::vec2 block_size = glm::vec2(logicSpace. width / 10, logicSpace.height / 12);
    string color_for_lives[5] = { "rect_green_1", "rect_green_2" , "rect_green_3" , "rect_green_4" , "rect_green_5" };
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 10; ++j) {
            int lives = blocks.grid[i][j];
            float pos_x = block_size.x * j + 0.025 * block_size.x;
            float pos_y = block_size.y * 6 + block_size.y * i + 0.025 * block_size.y;
            if (lives != 0) {
                string color = color_for_lives[lives - 1];
                modelMatrix = visMatrix * transform2D::Translate(pos_x, pos_y);
                modelMatrix *= transform2D::Scale(block_size.x * 0.95, block_size.y * 0.95);
                BlockCollision(j, i, block_size.x, block_size.y);
                RenderMesh2D(meshes[color], shaders["VertexColor"], modelMatrix);
            } else if (blocks.scale[i][j] > 0) {
                float scaled_width = block_size.x * 0.95 * blocks.scale[i][j];
                float scaled_height = block_size.y * 0.95 * blocks.scale[i][j];
                modelMatrix = visMatrix * transform2D::Translate(pos_x + (block_size.x - scaled_width) / 2, pos_y + (block_size.y - scaled_height) / 2);
                modelMatrix *= transform2D::Scale(scaled_width, scaled_height);
                RenderMesh2D(meshes["rect_red_full"], shaders["VertexColor"], modelMatrix);
                blocks.scale[i][j] -= 0.01f;
            }
        }
    }

    // Render ship + collisions
    for (int i = 0; i < 17; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (placedPieces[i][j] != 0) {
                float offset_x = i - ship.min.x - ship.length / 2;
                float offset_y = j - ship.min.y - ship.height / 2;
                float block_x = ship.start.x + p1.width / 2 * offset_x + ship.movement;
                float block_y = ship.start.y + p2.height / 2 * offset_y;
                ShipCollision(block_x, block_y, p1.width / 2, p1.height / 2);
                modelMatrix = visMatrix * transform2D::Translate(block_x, block_y);
                modelMatrix *= transform2D::Scale(p1.width / 2, p1.height / 2);
                string name = "piece" + to_string(placedPieces[i][j]);
                RenderMesh2D(meshes[name], shaders["VertexColor"], modelMatrix);
            }
        }

    }

    // Wall checks
    if (ball.pos.y - ball.radius <= 0) {
        ball.isMoving = false;
        ball.isCreated = false;
        lives--;
        if (lives == 0 || score == 3500) {
            GAME_STATE = 2;
        }
    }
    if (ball.pos.x + ball.radius >= logicSpace.width) {
        ball.velocity.x *= -1;
        ball.pos.x = logicSpace.width - ball.radius - 0.1f;
    }
    if (ball.pos.x - ball.radius <= 0) {
        ball.velocity.x *= -1;
        ball.pos.x = ball.radius + 0.1f;
    }
    if (ball.pos.y + ball.radius >= logicSpace.height / 12 * 11) {
        ball.velocity.y *= -1;
        ball.pos.y = logicSpace.height / 12 * 11 - ball.radius - 0.1f;
    }
    modelMatrix = visMatrix * transform2D::Translate(ball.pos.x, ball.pos.y);
    modelMatrix *= transform2D::Scale(ball.radius, ball.radius);
    RenderMesh2D(meshes["ball"], shaders["VertexColor"], modelMatrix);

    modelMatrix = visMatrix * transform2D::Translate(0, logicSpace.height / 12 * 11);
    modelMatrix *= transform2D::Scale(logicSpace.width, 1);
    RenderMesh2D(meshes["barrier"], shaders["VertexColor"], modelMatrix);

    std::string scoretext = "SCORE: " + to_string(score);
    textRenderer->RenderText(scoretext, 10, 10, 0.8f, glm::vec3(0.0f, 1.0f, 0.0f));
    std::string livestext = "LIVES: " + to_string(lives);
    textRenderer->RenderText(livestext, 1075, 10, 0.8f, glm::vec3(0.9f, 0.8f, 0.2f));

    // Screen shake
    if (shake) {
        shake_timer -= deltaTime;
        float offsetX = sin(shake_timer * 35.0f) * 0.05f;
        float offsetY = cos(shake_timer * 35.0f) * 0.05f;
        logicSpace.x += offsetX;
        logicSpace.y += offsetY;
        if (shake_timer <= 0) {
            shake = false;
            logicSpace.x = 0;
            logicSpace.y = 0;
        }
    }

}

void Tema1::EndScreen() {
    if (score > highscore) {
        highscore = score;
    }
    textRenderer->RenderText("GAME OVER!", 500, 200, 1, glm::vec3(0.8f, 0.0f, 0.0f));
    std::string scoretext = "SCORE: " + to_string(score);
    textRenderer->RenderText(scoretext, 575, 275, 0.5f, glm::vec3(0.0f, 1.0f, 0.0f));
    std::string highscoretext = "HIGHSCORE: " + to_string(highscore);
    textRenderer->RenderText(highscoretext, 550, 300, 0.5f, glm::vec3(1, 0.9f, 0.0f));
    textRenderer->RenderText("Press R to return to main menu", 300, 600, 0.8f, glm::vec3(0.0f, 0.2f, 0.0f));
}

glm::vec2 Tema1::TransfMouse(float mouse_x, float mouse_y)
{
    float sx, sy, tx, ty, smin;
    glm::ivec2 resolution = window->GetResolution();
    sx = viewSpace.width / logicSpace.width;
    sy = viewSpace.height / logicSpace.height;
    if (sx < sy)
        smin = sx;
    else
        smin = sy;
    tx = viewSpace.x - smin * logicSpace.x;
    ty = viewSpace.y - smin * logicSpace.y;

    float new_x = (mouse_x - tx) / smin;
    float new_y = ((float)resolution.y - mouse_y - ty) / smin;

    return glm::vec2(new_x, new_y);

}


void Tema1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event
    if (isSelected1) {
        glm::vec2 mouse = TransfMouse(mouseX, mouseY);
        p1_copy[p1_count + 1].height = p1.height;
        p1_copy[p1_count + 1].width = p1.width;
        p1_copy[p1_count + 1].x = mouse.x - p1.width / 2;
        p1_copy[p1_count + 1].y = mouse.y - p1.height / 2;
    }

    if (isSelected2) {
        glm::vec2 mouse = TransfMouse(mouseX, mouseY);
        p2_copy[p2_count + 1].height = p1.height;
        p2_copy[p2_count + 1].width = p1.width;
        p2_copy[p2_count + 1].x = mouse.x - p1.width / 2;
        p2_copy[p2_count + 1].y = mouse.y - p1.height / 2;
    }

    if (isSelected3) {
        glm::vec2 mouse = TransfMouse(mouseX, mouseY);
        p3_copy[p3_count + 1].height = p3.height;
        p3_copy[p3_count + 1].width = p3.width;
        p3_copy[p3_count + 1].x = mouse.x - p3.width / 2;
        p3_copy[p3_count + 1].y = mouse.y - p3.height / 2;
    }

    if (isSelected4) {
        glm::vec2 mouse = TransfMouse(mouseX, mouseY);
        p4_copy[p4_count + 1].height = p4.height;
        p4_copy[p4_count + 1].width = p4.width;
        p4_copy[p4_count + 1].x = mouse.x - p4.width / 2;
        p4_copy[p4_count + 1].y = mouse.y - p4.height / 2;
    }
    
}



void Tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button press event
    if (IS_BIT_SET(button, GLFW_MOUSE_BUTTON_LEFT) && !isSelected1 && !isSelected2 && !isSelected3 && !isSelected4) {
        glm::vec2 mouse = TransfMouse(mouseX, mouseY);
        if (mouse.x >= p1.x && mouse.y >= p1.y &&
            mouse.x <= p1.x + p1.width && mouse.y <= p1.y + p1.height) {
            isSelected1 = true;
            p1_copy[p1_count + 1].isSelected = true;
        }
        if (mouse.x >= p2.x && mouse.y >= p2.y &&
            mouse.x <= p2.x + p2.width && mouse.y <= p2.y + p2.height) {
            isSelected2 = true;
            p2_copy[p2_count + 1].isSelected = true;
        }
        if (mouse.x >= p3.x && mouse.y >= p3.y &&
            mouse.x <= p3.x + p3.width && mouse.y <= p3.y + p3.height) {
            isSelected3 = true;
            p3_copy[p3_count + 1].isSelected = true;
        }
        if (mouse.x >= p4.x && mouse.y >= p4.y &&
            mouse.x <= p4.x + p4.width && mouse.y <= p4.y + p4.height) {
            isSelected4 = true;
            p4_copy[p4_count + 1].isSelected = true;
        }
        glm::vec2 pos = GetMouseOnGrid(mouse.x, mouse.y);
        CheckPiece(pos.x, pos.y, p1_copy, p1_count, 1);
        CheckPiece(pos.x, pos.y, p2_copy, p2_count, 2);
        CheckPiece(pos.x, pos.y, p3_copy, p3_count, 3);
        CheckPiece(pos.x, pos.y, p4_copy, p4_count, 4);
        float start_x = logicSpace.width / 3.5 + 10 * p1.width * 1.75;
        float start_y = logicSpace.height * 0.85;
        if (mouse.x >= start_x && mouse.y >= start_y &&
            mouse.x <= start_x + p1.width && mouse.y <= start_y + p1.height &&
            canStart) {
            GAME_STATE = 1;
            for (int i = 0; i < 5; ++i) {
                for (int j = 0; j < 10; ++j) {
                    blocks.grid[i][j] = i + 1;
                    blocks.scale[i][j] = 1;
                }
            }
        }

    }
}



void Tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button release event
    glm::vec2 mouse = TransfMouse(mouseX, mouseY);
    // Release piece
    if (isSelected1) {
        placePiece(mouse.x, mouse.y, p1_copy, p1_count, 1);
    }
    if (isSelected2) {
        placePiece(mouse.x, mouse.y, p2_copy, p2_count, 2);
    }
    if (isSelected3) {
        placePiece(mouse.x, mouse.y, p3_copy, p3_count, 3);
    }
    if (isSelected4) {
        placePiece(mouse.x, mouse.y, p4_copy, p4_count, 4);
    }
}

void Tema1::OnInputUpdate(float deltaTime, int mods)
{
    // Move ship
    float first_block_x = ship.start.x - p1.width / 2 * ship.length / 2 + ship.movement;
    float last_block_x = first_block_x + ship.length * p1.width / 2;
    if (window->KeyHold(GLFW_KEY_A) && first_block_x >= 0) {
        ship.movement -= ship.speed * deltaTime;
    }
    if (window->KeyHold(GLFW_KEY_D) && last_block_x <= logicSpace.width) {
        ship.movement += ship.speed * deltaTime;
    }
}

void Tema1::OnKeyPress(int key, int mods)
{
    if (key == GLFW_KEY_SPACE && GAME_STATE == 1) {
        ball.isMoving = true;
    }
    if (key == GLFW_KEY_R && GAME_STATE == 2) {
        GAME_STATE = 0;
        lives = 3;
        score = 0;
    }
}
