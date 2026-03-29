#pragma once

#include "components/simple_scene.h"
#include "components/text_renderer.h"

namespace m1
{
    class Tema1 : public gfxc::SimpleScene
    {
    public:
        struct ViewportSpace
        {
            ViewportSpace() : x(0), y(0), width(1), height(1) {}
            ViewportSpace(int x, int y, int width, int height)
                : x(x), y(y), width(width), height(height) {
            }
            int x;
            int y;
            int width;
            int height;
        };

        struct LogicSpace
        {
            LogicSpace() : x(0), y(0), width(1), height(1) {}
            LogicSpace(float x, float y, float width, float height)
                : x(x), y(y), width(width), height(height) {
            }
            float x;
            float y;
            float width;
            float height;
        };

        struct Piece {

            Piece() : x(-50), y(-50), width(1), height(1), pos(0, 0), isPlaced(false), isSelected(false) {}
            Piece(float x, float y, float width, float height, glm::vec2 pos, bool isPlaced, bool isSelected)
                : x(x), y(y), width(width), height(height) , pos(pos), isPlaced(isPlaced), isSelected(isSelected){
            }
            float x;
            float y;
            float width;
            float height;
            glm::vec2 pos;
            bool isPlaced;
            bool isSelected;
            
        };

        struct Grid {

            Grid() : start(0, 0), end(0, 0), sq(0, 0), width(0), height(0) {}
            Grid(glm::vec2 start,glm::vec2 end, glm::vec2 sq, float width, float height)
                : start(start), end(end), sq(sq), width(width), height(height) {
            }
            glm::vec2 start;
            glm::vec2 end;
            glm::vec2 sq;
            float width;
            float height;
        };

        struct Ship {
            Ship() : movement(0) , length(0), height(0), start(0, 0), min(17, 10), max(0, 0) {}
            Ship(int movement, int length, int height, glm::vec2 start, glm::vec2 min, glm::vec2 max)
                : movement(movement), length(length), height(height), start(start), min(min), max(max){
            }
            float movement;
            float speed;
            float length;
            float height;
            glm::vec2 start;
            glm::vec2 min;
            glm::vec2 max;

        };

        struct Ball {
            Ball() : pos(0.0f, 0.0f), radius(0.0f), velocity(0.0f, 0.0f), speed(0.0f), isCreated(false), isMoving(false) {}
            Ball(glm::vec2 pos, float radius, glm::vec2 velocity, float speed, bool isCreated, bool isMoving)
                : pos(pos), radius(radius), velocity(velocity), speed(speed), isCreated(isCreated), isMoving(isMoving) {
            }

            glm::vec2 pos;
            float radius;
            glm::vec2 velocity;
            float speed;
            bool isCreated;
            bool isMoving;
        };


        struct Blocks {
            glm::vec2 block_size;
            float offset;
            int grid[5][10] = { 0 };
            float scale[5][10] = { 1 };
        };

        bool isSelected1 = false;
        bool isSelected2 = false;
        bool isSelected3 = false;
        bool isSelected4 = false;
        int p1_count = -1;
        int p2_count = -1;
        int p3_count = -1;
        int p4_count = -1;
        bool isOccupied[17][10] = { false };
        int placedPieces[17][10] = { 0 };
        glm::vec3 start_color;

    public:
        Tema1();
        ~Tema1();

        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;
        void ShipCollision(float pos_x, float pos_y, float length, float height);
        void BlockCollision(int x, int y, float length, float height);
        void MainMenu(glm::mat3 visMatrix);
        void BreakOut(glm::mat3 modelMatrix, float deltaTime);
        void EndScreen();
        
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;

        // Sets the logic space and view space
        // logicSpace: { x, y, width, height }
        // viewSpace: { x, y, width, height }
        glm::mat3 VisualizationTransf2D(const LogicSpace& logicSpace, const ViewportSpace& viewSpace);
        glm::mat3 VisualizationTransf2DUnif(const LogicSpace& logicSpace, const ViewportSpace& viewSpace);
        glm::vec2 Tema1::TransfMouse(float mouse_x, float mouse_y);
        bool ValidateShip();
        int dfs(int i, int j, bool isVisited[17][10]);
        void DeletePiece(int pos, Piece p[]);
        void CheckPiece(int pos_x, int pos_y, Piece p[], int& count, int type);
        glm::vec2 GetMouseOnGrid(int mouse_x, int mouse_y);
        void placePiece(int mouse_x, int mouse_y, Piece p[], int &count, int type);
        void OnInputUpdate(float deltaTime, int mods);
        void OnKeyPress(int key, int mods);
        void SetViewportArea(const ViewportSpace& viewSpace, glm::vec3 colorColor = glm::vec3(0), bool clear = true);

    protected:
        float length;
        ViewportSpace viewSpace;
        LogicSpace logicSpace;
        Piece p1;
        Piece p2;
        Piece p3;
        Piece p4;
        Piece p1_copy[155];
        Piece p2_copy[155];
        Piece p3_copy[155];
        Piece p4_copy[155];
        Grid grid;
        Ship ship;
        Ball ball;
        Blocks blocks;
        int GAME_STATE = 0;
        bool canStart = true;
        bool shake = false;
        float shake_timer;
        glm::vec2 oldLogic;
        glm::mat3 modelMatrix, visMatrix;
        gfxc::TextRenderer* textRenderer;
        int score;
        int highscore;
        int lives;
    };
}   // namespace m1
