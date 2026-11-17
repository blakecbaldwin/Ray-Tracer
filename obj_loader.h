#ifndef OBJ_LOADER_H
#define OBJ_LOADER_H

#include "file_util.h"
#include "Triangle.hpp"

inline std::vector<Triangle> loadObj(std::string path)
{
  std::vector<Vector3> vertices;
  std::vector<Triangle> triangles;

  // Read the obj file line by line
  for (std::string line : readLines(path))
  {
    std::istringstream input(line);
    std::string type;
    input >> type;

    // Line starts with V is vertex, line starts with F is face
    if (type == "v")
    {
      Vector3 vertex;
      input >> vertex.x >> vertex.y >> vertex.z;
      vertices.push_back(vertex);
    }
    else if (type == "f")
    {
      std::string first, second, third, fourth;
      input >> first >> second >> third;

      // Get the vertex number, then change to a zero-based index
      int a = std::stoi(split(first, '/')[0]) - 1;
      int b = std::stoi(split(second, '/')[0]) - 1;
      int c = std::stoi(split(third, '/')[0]) - 1;
      triangles.push_back(Triangle{vertices[a], vertices[b], vertices[c]});

      // if there is a fourth vertex, create a second triangle to form a quad
      if (input >> fourth)
      {
        int d = std::stoi(split(fourth, '/')[0]) - 1;
        triangles.push_back(Triangle{vertices[a], vertices[c], vertices[d]});
      }
    }
  }
  return triangles;
}

#endif
