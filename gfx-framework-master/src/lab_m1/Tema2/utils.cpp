#include "lab_m1/Tema2/Tema2.h"

#include <vector>
#include <string>
#include <iostream>
#include <cmath>

using namespace std;
using namespace m1;

// Builds the structure for the railroad
void Tema2::BuildRailRoad() {
    float segments = 8;
    Rail* branch1 = nullptr;
    Rail* branch2 = nullptr;
    branch1end = nullptr;
    branch2end = nullptr;

    // Create first rails
    railroad = new Rail();
    railList.push_back(railroad);
    railroad->startPos = glm::vec3(-20, 0.2f, -20);
    railroad->endPos = railroad->startPos + glm::vec3(5, 0, 0);
    railroad->dir = glm::vec3(1, 0, 0);
    railroad->isTunnel = true;
    Rail* crt = railroad;
    float built = 0;

    // Upper side
    for (int i = 0; i < segments - 1; ++i) {
        Rail* newrail = new Rail();
        railList.push_back(newrail);
        newrail->startPos = crt->endPos;
        newrail->endPos = newrail->startPos + glm::vec3(5, 0, 0);
        newrail->dir = glm::vec3(1, 0, 0);
        crt->next = newrail;
        crt = crt->next;
        if (i == 5) {
            crt->isBridge = true;
        }
        if (i == 0) {
            crt->isTunnel = true;
        }
        if (i == 3) {
            faststation = crt;
        }
    }

    // Right side
    for (int i = 0; i < segments; ++i) {
        Rail* newrail = new Rail();
        railList.push_back(newrail);
        newrail->startPos = crt->endPos;
        newrail->endPos = newrail->startPos + glm::vec3(0, 0, 5);
        newrail->dir = glm::vec3(0, 0, 1);
        crt->next = newrail;
        crt = crt->next;
        if (i == 4) {
            branch1end = crt;
        }
        if (i == 6) {
            crt->isBridge = true;
        }
    }

    // Lower side
    for (int i = 0; i < segments; ++i) {
        Rail* newrail = new Rail();
        railList.push_back(newrail);
        newrail->startPos = crt->endPos;
        newrail->endPos = newrail->startPos + glm::vec3(-5, 0, 0);
        newrail->dir = glm::vec3(-1, 0, 0);
        crt->next = newrail;
        crt = crt->next;
        if (i == 4) {
            branch2end = crt;
        }
        if (i == 5) {
            centralstation = crt;
        }
    }

    // Left side
    for (int i = 0; i < segments; ++i) {
        Rail* newrail = new Rail();
        railList.push_back(newrail);
        newrail->startPos = crt->endPos;
        newrail->endPos = newrail->startPos + glm::vec3(0, 0, -5);
        newrail->dir = glm::vec3(0, 0, -1);
        crt->next = newrail;
        crt = crt->next;
        if (i == 3) {
            branch1 = crt;
            switchrail1 = crt;
        }
        if (i == 1) {
            crt->isBridge = true;
        }
        if (i >= 6) {
            crt->isTunnel = true;
        }
    }
    crt->next = railroad;
    car1rail = crt;

    // Initialize rail for first branch
    Rail* newbranch = new Rail();
    railList.push_back(newbranch);
    newbranch->startPos = branch1->endPos;
    newbranch->endPos = newbranch->startPos + glm::vec3(5, 0, 0);
    newbranch->dir = glm::vec3(1, 0, 0);
    branch1->right = newbranch;
    branch1 = branch1->right;

    // First branch (horizontal)
    for (int i = 0; i < segments - 1; ++i) {
        Rail* newrail = new Rail();
        railList.push_back(newrail);
        newrail->startPos = branch1->endPos;
        newrail->endPos = newrail->startPos + glm::vec3(5, 0, 0);
        newrail->dir = glm::vec3(1, 0, 0);
        branch1->next = newrail;
        branch1 = branch1->next;
        if (i == 2) {
            branch2 = branch1;
            switchrail2 = branch1;
        }
        if (i == 3) {
            slowstation = branch1;
        }
        if (i == 5) {
            branch1->isBridge = true;
        }
    }
    branch1->next = branch1end;

    // Initialize rail for second branch
    Rail* lastbranch = new Rail();
    railList.push_back(lastbranch);
    lastbranch->startPos = branch2->endPos;
    lastbranch->endPos = lastbranch->startPos + glm::vec3(0, 0, 5);
    lastbranch->dir = glm::vec3(0, 0, 1);
    branch2->right = lastbranch;
    branch2 = branch2->right;

    // Second branch (vertical)
    for (int i = 0; i < segments / 2 - 1; ++i) {
        Rail* newrail = new Rail();
        railList.push_back(newrail);
        newrail->startPos = branch2->endPos;
        newrail->endPos = newrail->startPos + glm::vec3(0, 0, 5);
        newrail->dir = glm::vec3(0, 0, 1);
        branch2->next = newrail;
        branch2 = branch2->next;
        if (i == 1) {
            branch2->isBridge = true;
        }
    }
    branch2->next = branch2end;
}

// Renders box with given position, color and scale (mainly used for rails)
void Tema2::RenderSegment(glm::mat4 m, glm::vec3 pos, glm::vec3 scale, glm::vec3 color) {
    m = glm::translate(m, pos);
    m = glm::scale(m, scale);
    RenderMesh(meshes["box"], shaders["TrainShader"], m, color);
}

// Renders horizontal rail
void Tema2::RenderVariantX(glm::mat4 m, Rail* rail) {
    // Color rail in red if broken, black otherwise
    glm::vec3 color = glm::vec3(0, 0, 0);
    if (rail->isBroken) {
        color = glm::vec3(1, 0, 0);
    }

    glm::vec3 scalex = glm::vec3(5, 0.1f, 1);

    // Compute position
    float middle = rail->startPos.x + ((rail->endPos.x - rail->startPos.x) / 2.0f);
    glm::vec3 pos = glm::vec3(middle, 0.2f, rail->startPos.z);
    RenderSegment(m, pos, scalex, color);

    if (rail->isBridge) {
        // Bridge
        RenderSegment(m, pos + glm::vec3(0, 0.1f, 0.3f), glm::vec3(5, 0.005f, 0.2f), glm::vec3(1, 1, 1));
        RenderSegment(m, pos + glm::vec3(0, 0.1f, -0.3f), glm::vec3(5, 0.005f, 0.2f), glm::vec3(1, 1, 1));
    }
    else if (rail->isTunnel) {
        // Tunnel
        RenderSegment(m, pos + glm::vec3(0.5f, 0.1f, 0), glm::vec3(0.8f, 0.005f, 0.8f), glm::vec3(1, 1, 1));
        RenderSegment(m, pos + glm::vec3(-0.5f, 0.1f, 0), glm::vec3(0.8f, 0.005f, 0.8f), glm::vec3(1, 1, 1));
        RenderSegment(m, pos + glm::vec3(1.5f, 0.1f, 0), glm::vec3(0.8f, 0.005f, 0.8f), glm::vec3(1, 1, 1));
        RenderSegment(m, pos + glm::vec3(-1.5f, 0.1f, 0), glm::vec3(0.8f, 0.005f, 0.8f), glm::vec3(1, 1, 1));
    }
}

// Renders vertical rail
void Tema2::RenderVariantZ(glm::mat4 m, Rail* rail) {
    // Color rail in red if broken, black otherwise
    glm::vec3 color = glm::vec3(0, 0, 0);
    if (rail->isBroken) {
        color = glm::vec3(1, 0, 0);
    }

    glm::vec3 scalez = glm::vec3(1, 0.1f, 5);

    // Compute position
    float middle = rail->startPos.z + ((rail->endPos.z - rail->startPos.z) / 2.0f);
    glm::vec3 pos = glm::vec3(rail->startPos.x, 0.2f, middle);
    RenderSegment(m, pos, scalez, color);

    if (rail->isBridge) {
        // Bridge
        RenderSegment(m, pos + glm::vec3(0.3f, 0.1f, 0), glm::vec3(0.2f, 0.005f, 5), glm::vec3(1, 1, 1));
        RenderSegment(m, pos + glm::vec3(-0.3f, 0.1f, 0), glm::vec3(0.2f, 0.005f, 5), glm::vec3(1, 1, 1));
    }
    else if (rail->isTunnel) {
        // Tunnel
        RenderSegment(m, pos + glm::vec3(0, 0.1f, 0.5f), glm::vec3(0.8f, 0.005f, 0.8f), glm::vec3(1, 1, 1));
        RenderSegment(m, pos + glm::vec3(0, 0.1f, -0.5f), glm::vec3(0.8f, 0.005f, 0.8f), glm::vec3(1, 1, 1));
        RenderSegment(m, pos + glm::vec3(0, 0.1f, 1.5f), glm::vec3(0.8f, 0.005f, 0.8f), glm::vec3(1, 1, 1));
        RenderSegment(m, pos + glm::vec3(0, 0.1f, -1.5f), glm::vec3(0.8f, 0.005f, 0.8f), glm::vec3(1, 1, 1));
    }
}

// Renders railroad
void Tema2::RenderRail() {
    glm::mat4 railMatrix = glm::mat4(1);
    Rail* iter = railroad;
    Rail* branch1 = nullptr;
    Rail* branch2 = nullptr;
    // Render first rail
    RenderVariantX(railMatrix, iter);
    iter = iter->next;
    // Render square railroad (up, left, down, right)
    while (iter != railroad) {
        railMatrix = glm::mat4(1);
        if (iter->dir.x == 1 || iter->dir.x == -1) {
            RenderVariantX(railMatrix, iter);
        }
        else if (iter->dir.z == 1 || iter->dir.z == -1) {
            RenderVariantZ(railMatrix, iter);
        }
        if (iter->right != nullptr) {
            // Remember first branch
            branch1 = iter->right;
        }
        iter = iter->next;
    }

    // Render first branch
    while (branch1 != branch1end) {
        railMatrix = glm::mat4(1);
        RenderVariantX(railMatrix, branch1);
        if (branch1->right != nullptr) {
            // Remember second branch
            branch2 = branch1->right;
        }
        branch1 = branch1->next;
    }
    
    // Render second branch
    while (branch2 != branch2end) {
        railMatrix = glm::mat4(1);
        RenderVariantZ(railMatrix, branch2);
        branch2 = branch2->next;
    }
}

// Rotates vehicle depending on its current rail orrientation
void Tema2::RotateObject(glm::mat4& m, Train obj) {
    if (obj.rail->dir.x == 1) {
        m = glm::rotate(m, 0.0f, glm::vec3(0, 1, 0));
    }
    else if (obj.rail->dir.x == -1) {
        m = glm::rotate(m, glm::radians(180.0f), glm::vec3(0, 1, 0));
    }
    else if (obj.rail->dir.z == 1) {
        m = glm::rotate(m, glm::radians(-90.0f), glm::vec3(0, 1, 0));
    }
    else if (obj.rail->dir.z == -1) {
        m = glm::rotate(m, glm::radians(90.0f), glm::vec3(0, 1, 0));
    }
}

// Create progress bar
void Tema2::RenderProgress(glm::vec3 pos, float progress, glm::vec3 color)
{
    // Render outline
    glm::mat4 barMatrix = glm::mat4(1);
    barMatrix = glm::translate(barMatrix, pos);
    barMatrix = glm::scale(barMatrix, glm::vec3(5, 0.5, 0.1f));
    RenderMesh(meshes["box"], shaders["TrainShader"], barMatrix, glm::vec3(0.3f, 0.3f, 0.3f));

    // Render bar
    barMatrix = glm::mat4(1);
    barMatrix = glm::translate(barMatrix, pos + glm::vec3(-2.5 + 2.5 * progress, 0, 0));
    barMatrix = glm::scale(barMatrix, glm::vec3(5 * progress, 0.49f, 0.11f));
    RenderMesh(meshes["box"], shaders["TrainShader"], barMatrix, color);
}