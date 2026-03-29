#pragma once

#include <string>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"

namespace creator {
	Mesh* CreateLine(const std::string& name, glm::vec3 pointA, glm::vec3 pointB, glm::vec3 color);

	Mesh* CreateRectangle(const std::string& name, glm::vec3 leftBottomCorner, float length, float height, glm::vec3 color, bool fill = false);

	Mesh* CreateStart(const std::string& name, glm::vec3 leftBottomCorner, float length, float height, glm::vec3 color);

	Mesh* CreateEngine(const std::string& name, glm::vec3 leftBottomCorner, float length, float height);

	Mesh* CreateBumper(const std::string& name, glm::vec3 leftBottomCorner, float length, float height);

	Mesh* CreateCannon(const std::string& name, glm::vec3 leftBottomCorner, float length, float height);

	Mesh* CreateCircle(const std::string& name, glm::vec3 center, float radius, glm::vec3 color);
}