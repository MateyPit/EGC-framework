#include "lab_m1/Tema1/Tema1.h"

#include <vector>
#include <iostream>
#include <string>

#include "lab_m1/Tema1/transform2D.h"
#include "lab_m1/Tema1/creator.h"

using namespace std;
using namespace m1;

void Tema1::ShipCollision(float pos_x, float pos_y, float length, float height) {
    float ship_length = ship.length * p1.width / 2;
    float ship_center = ship.start.x + ship.movement + ship.length / 2;


    // Top
    if (ball.pos.y - ball.radius <= pos_y + height &&
        ball.pos.y > pos_y &&
        ball.pos.x >= pos_x &&
        ball.pos.x <= pos_x + length) {
        float angle = (ball.pos.x - ship_center) / (ship_length / 2.0f) * glm::radians(45.0f);
        ball.velocity.x = sin(angle);
        ball.velocity.y = cos(angle);
        ball.velocity = glm::normalize(ball.velocity);
        //return;
    }


    // Left
    if (ball.pos.x + ball.radius >= pos_x && ball.pos.x + ball.radius <= pos_x + length &&
        ball.pos.y >= pos_y && ball.pos.y <= pos_y + height) {
        ball.velocity.x *= -1;
        ball.pos.x = pos_x - ball.radius - 0.1f;
        //return;
    }


    // Right
    if (ball.pos.x - ball.radius <= pos_x + length && ball.pos.x - ball.radius >= pos_x &&
        ball.pos.y >= pos_y && ball.pos.y <= pos_y + height) {
        ball.velocity.x *= -1;
        ball.pos.x = pos_x + length + ball.radius + 0.1f;
        //return;
    }


    // Bottom
    if (ball.pos.x >= pos_x && ball.pos.x <= pos_x + length &&
        ball.pos.y + ball.radius >= pos_y && ball.pos.y + ball.radius <= pos_y + height) {
        ball.velocity.y *= -1;
        ball.pos.y = pos_y - ball.radius - 0.1f;
        //return;
    }
}

void Tema1::BlockCollision(int x, int y, float length, float height) {
    float pos_x = length * x;
    float pos_y = height * 6 + height * y;

    if (ball.pos.y - ball.radius <= pos_y + height && ball.pos.y > pos_y &&
        ball.pos.x >= pos_x && ball.pos.x <= pos_x + length) {
        ball.velocity.y *= -1;
        ball.pos.y = pos_y + height + ball.radius + 0.5f;
        score += 10 * blocks.grid[y][x];
        blocks.grid[y][x]--;
        shake = true;
        shake_timer = 0.2f;
        //return;
    }

    if (ball.pos.x + ball.radius >= pos_x && ball.pos.x + ball.radius <= pos_x + length &&
        ball.pos.y >= pos_y && ball.pos.y <= pos_y + height) {
        ball.velocity.x *= -1;
        ball.pos.x = pos_x - ball.radius - 0.1f;
        score += 10 * blocks.grid[y][x];
        blocks.grid[y][x]--;
        shake = true;
        shake_timer = 0.2f;
        //return;
    }

    if (ball.pos.x - ball.radius <= pos_x + length && ball.pos.x - ball.radius >= pos_x &&
        ball.pos.y >= pos_y && ball.pos.y <= pos_y + height) {
        ball.velocity.x *= -1;
        ball.pos.x = pos_x + length + ball.radius + 0.1f;
        score += 10 * blocks.grid[y][x];
        blocks.grid[y][x]--;
        shake = true;
        shake_timer = 0.2f;
        //return;
    }

    if (ball.pos.x >= pos_x && ball.pos.x <= pos_x + length &&
        ball.pos.y + ball.radius >= pos_y && ball.pos.y + ball.radius <= pos_y + height) {
        ball.velocity.y *= -1;
        ball.pos.y = pos_y - ball.radius - 0.1f;
        score += 10 * blocks.grid[y][x];
        blocks.grid[y][x]--;
        shake = true;
        shake_timer = 0.2f;
        //return;
    }
}