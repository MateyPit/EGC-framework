#include "creator.h"

#include <vector>

#include "core/engine.h"
#include "utils/gl_utils.h"

Mesh* creator::CreateLine(const std::string& name, glm::vec3 pointA, glm::vec3 pointB, glm::vec3 color) {
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(pointA, color),
        VertexFormat(pointB, color)
    };

    std::vector<unsigned int> indices = {0, 1};

    Mesh* line = new Mesh(name);

    line->SetDrawMode(GL_LINES);

    line->InitFromData(vertices, indices);
    return line;
}

Mesh* creator::CreateRectangle(const std::string& name,glm::vec3 leftBottomCorner, float length, float height, glm::vec3 color,bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(length, height, 0), color),
        VertexFormat(corner + glm::vec3(0, height, 0), color)
    };

    Mesh* rectangle = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3 };

    if (!fill) {
        rectangle->SetDrawMode(GL_LINE_LOOP);
    }
    else {
        // Draw 2 triangles. Add the remaining 2 indices
        indices.push_back(0);
        indices.push_back(2);
    }

    rectangle->InitFromData(vertices, indices);
    return rectangle;
}

Mesh* creator::CreateStart(const std::string& name, glm::vec3 leftBottomCorner, float length, float height, glm::vec3 color) {
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(length / 2, height / 2, 0), color),
        VertexFormat(corner + glm::vec3(0, height, 0), color),
        VertexFormat(corner + glm::vec3(length, height, 0), color)
    };

    Mesh* start = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 
                                          3, 0, 2,
                                          4, 3, 2};

    start->InitFromData(vertices, indices);
    return start;
}

Mesh* creator::CreateEngine(const std::string& name, glm::vec3 leftBottomCorner, float length, float height) {
    glm::vec3 corner = leftBottomCorner;
    glm::vec3 engine_color = glm::vec3(1, 0.6f, 0.2f);
    glm::vec3 fire_color = glm::vec3(1, 0.4f, 0);

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, engine_color),
        VertexFormat(corner + glm::vec3(length, 0, 0), engine_color),
        VertexFormat(corner + glm::vec3(length, height, 0), engine_color),
        VertexFormat(corner + glm::vec3(0, height, 0), engine_color),
        VertexFormat(corner + glm::vec3(length * 0.05f, 0, 0), fire_color),
        VertexFormat(corner + glm::vec3(length * 0.95f, 0, 0), fire_color),
        VertexFormat(corner + glm::vec3(length * 0.95f, -height * 0.75, 0), fire_color),
        VertexFormat(corner + glm::vec3(length * 0.05f, -height * 0.75, 0), fire_color),
        VertexFormat(corner + glm::vec3(length * 0.70f, -height * 0.75, 0), fire_color),
        VertexFormat(corner + glm::vec3(length * 0.55f, -height * 0.75, 0), fire_color),
        VertexFormat(corner + glm::vec3(length * 0.35f, -height * 0.75, 0), fire_color)
    };

    Mesh* engine = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2,
                                          3, 0, 2,
                                          4, 5, 6,
                                          4, 5, 7, 
                                          4, 5, 8,
                                          4, 5, 9,
                                          4, 5, 10, };

    engine->InitFromData(vertices, indices);
    return engine;
}

Mesh* creator::CreateBumper(const std::string& name, glm::vec3 leftBottomCorner, float length, float height) {
    glm::vec3 corner = leftBottomCorner;
    glm::vec3 square_color = glm::vec3(0.9f, 0.9f, 0.9f);
    glm::vec3 bumper_color = glm::vec3(0.8f, 0.7f, 0.5f);
    int segments = 50;
    glm::vec3 bumper_center = corner + glm::vec3(length / 2, height, 0);

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, square_color),
        VertexFormat(corner + glm::vec3(length, 0, 0), square_color),
        VertexFormat(corner + glm::vec3(length, height, 0), square_color),
        VertexFormat(corner + glm::vec3(0, height, 0), square_color),
        VertexFormat(bumper_center, bumper_color)
    };

    for (int i = 0; i <= segments; i++) {
        float angle = M_PI * i / segments;
        float x = bumper_center.x + length * 1.5 * cos(angle);
        float y = bumper_center.y + height * sin(angle);
        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), bumper_color));
    }

    Mesh* bumper = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2,
                                          3, 0, 2};

    for (int i = 0; i < segments; ++i) {
        indices.push_back(4);
        indices.push_back(5 + i);
        indices.push_back(5 + i + 1);

    }

    bumper->InitFromData(vertices, indices);
    return bumper;
}

Mesh* creator::CreateCannon(const std::string& name, glm::vec3 leftBottomCorner, float length, float height) {
    glm::vec3 corner = leftBottomCorner;
    glm::vec3 square_color = glm::vec3(0.9f, 0.9f, 0.9f);
    glm::vec3 semicircle_color = glm::vec3(0.8f, 0.8f, 0.8f);
    glm::vec3 barrel_color = glm::vec3(0.2f, 0.2f, 0.2f);
    int segments = 50;
    glm::vec3 semicircle_center = corner + glm::vec3(length / 2, height / 2, 0);

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, square_color),
        VertexFormat(corner + glm::vec3(length, 0, 0), square_color),
        VertexFormat(corner + glm::vec3(length, height / 2, 0), square_color),
        VertexFormat(corner + glm::vec3(0, height / 2, 0), square_color),
        VertexFormat(semicircle_center, semicircle_color)
    };

    for (int i = 0; i <= segments; i++) {
        float angle = M_PI * i / segments;
        float x = semicircle_center.x + length / 2 * cos(angle);
        float y = semicircle_center.y + height / 2 * sin(angle);
        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), semicircle_color));
    }

    vertices.push_back(VertexFormat(corner + glm::vec3(length * 0.1f, height / 2, 0), barrel_color));
    vertices.push_back(VertexFormat(corner + glm::vec3(length * 0.9f, height / 2, 0), barrel_color));
    vertices.push_back(VertexFormat(corner + glm::vec3(length * 0.1f, height * 2.9f, 0), barrel_color));
    vertices.push_back(VertexFormat(corner + glm::vec3(length * 0.9f, height * 2.9f, 0), barrel_color));
    vertices.push_back(VertexFormat(corner + glm::vec3(0, height * 3, 0), barrel_color));
    vertices.push_back(VertexFormat(corner + glm::vec3(length, height * 3, 0), barrel_color));

    Mesh* bumper = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2,
                                          3, 0, 2 };

    for (int i = 0; i < segments; ++i) {
        indices.push_back(4);
        indices.push_back(5 + i);
        indices.push_back(5 + i + 1);
    }

    indices.push_back(segments + 6);
    indices.push_back(segments + 7);
    indices.push_back(segments + 8);
    indices.push_back(segments + 7);
    indices.push_back(segments + 8);
    indices.push_back(segments + 9);
    indices.push_back(segments + 10);
    indices.push_back(segments + 11);
    indices.push_back(segments + 8);
    indices.push_back(segments + 8);
    indices.push_back(segments + 9);
    indices.push_back(segments + 11);



    bumper->InitFromData(vertices, indices);
    return bumper;
}

Mesh* creator::CreateCircle(const std::string& name, glm::vec3 center, float radius, glm::vec3 color)
{
    const int numSegments = 50;
    std::vector<unsigned int> indices;
    std::vector<VertexFormat> vertices = {
        VertexFormat(center, color)
    };

    for (int i = 0; i <= numSegments; i++) {
        float angle = 2 * M_PI * i / numSegments;
        float x = center.x + radius * cos(angle);
        float y = center.y + radius * sin(angle);
        vertices.push_back(VertexFormat(glm::vec3(x, y, center.z), color));
    }

    Mesh* circle = new Mesh(name);
    for (int i = 1; i <= numSegments; i++) {
        indices.push_back(0);
        indices.push_back(i);
        indices.push_back(i + 1);
    }

    circle->InitFromData(vertices, indices);
    return circle;
}

