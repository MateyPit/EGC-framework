#pragma once

#include "components/simple_scene.h"
#include "components/text_renderer.h"
#include "lab_m1/Tema2/camera.h"


namespace m1
{
    class Tema2 : public gfxc::SimpleScene
    {
    public:
        Tema2();
        ~Tema2();

        void Init() override;

    private:
        struct Rail {
            glm::vec3 startPos;
            glm::vec3 endPos;
            glm::vec3 dir;
            Rail* next;
            Rail* right;
            bool isBridge;
            bool isTunnel;
            bool isBroken;
            Rail() : startPos(0.0f), endPos(0.0f), dir(0.0f), next(nullptr), right(nullptr), 
                    isBridge(false), isTunnel(false), isBroken(false) {}
        };
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;
        void BuildRailRoad();
        void RenderRail();
        void RenderMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix, glm::vec3 color);
        void RenderSegment(glm::mat4 m, glm::vec3 pos, glm::vec3 scale, glm::vec3 color);
        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

        void RailMaintenance(float deltaTimeSeconds);
        void GameOver(float deltaTimeSeconds);
        void RenderProgress(glm::vec3 pos, float progress, glm::vec3 color);
        void Minimap();

        struct Train {
            glm::vec3 pos;
            glm::vec3 scale;
            Rail* rail;
            float rotation;
            float progress;
            float speed;
            bool isMoving;
            int turn;
            bool inStation;
        };

        void RotateObject(glm::mat4 &m, Train obj);
        void RenderVariantX(glm::mat4 m, Rail* rail);
        void RenderVariantZ(glm::mat4 m, Rail* rail);

    protected:
        implemented::Cam* camera;
        implemented::Cam* minimap;
        glm::mat4 projectionMatrix;
        glm::mat4 projectionMinimap;
        bool renderCameraTarget;
        float fov;
        Train train;
        Train car1;
        Train trolley;
        Rail *railroad;
        Rail* branch1end;
        Rail* branch2end;
        Rail* car1rail;
        Rail* centralstation;
        Rail* faststation;
        Rail* slowstation;
        Rail* switchrail1;
        Rail* switchrail2;
        gfxc::TextRenderer* textRenderer;
        bool switch1, switch2;
        int loops;
        std::vector<Rail*> railList;

        float breakTimer;
        float breakPeriod;
        int brokeCount;
        float stationTimer;
        float stationPeriod;
        float waitTimer;
        float waitPeriod;
        float repairTimer;
        float repairPeriod;
        int game_state;
        bool inRepair;
        float lever_angle;
        float lever_movement;
        bool trolley_pov;

        // TODO(student): If you need any other class variables, define them here.

    };
}   // namespace m1
