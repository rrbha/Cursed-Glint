#include "mesh.h"
#include <GL/freeglut.h>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <cstdio>

bool loadMesh(const char* filename, Mesh& mesh)
{
    Assimp::Importer importer;

    const aiScene* scene = importer.ReadFile(
        filename,
        aiProcess_Triangulate |
        aiProcess_GenSmoothNormals |
        aiProcess_OptimizeMeshes |
        aiProcess_JoinIdenticalVertices
    );

    if (!scene || !scene->HasMeshes()) {
        printf("Failed to load %s\n", filename);
        return false;
    }

    mesh.verts.clear();

    // Go through every mesh in the file
    for (unsigned int m = 0; m < scene->mNumMeshes; m++) {
        aiMesh* am = scene->mMeshes[m];

        // Go through every face (triangle)
        for (unsigned int f = 0; f < am->mNumFaces; f++) {
            aiFace& face = am->mFaces[f];
            if (face.mNumIndices != 3) continue;

            // Each face has 3 vertex indices
            for (unsigned int k = 0; k < 3; k++) {
                unsigned int i = face.mIndices[k];

                Vertex v;
                v.px = am->mVertices[i].x;
                v.py = am->mVertices[i].y;
                v.pz = am->mVertices[i].z;

                v.nx = am->mNormals[i].x;
                v.ny = am->mNormals[i].y;
                v.nz = am->mNormals[i].z;

                mesh.verts.push_back(v);
            }
        }
    }

    printf("Loaded %s: %u meshes, %zu vertices\n",
           filename, scene->mNumMeshes, mesh.verts.size());

//Print the size of the model, so we know how to scale it
    float mn[3] = { 1e9f, 1e9f, 1e9f };
    float mx[3] = { -1e9f, -1e9f, -1e9f };
    for (const Vertex& v : mesh.verts) {
        float p[3] = { v.px, v.py, v.pz };
        for (int k = 0; k < 3; k++) {
            if (p[k] < mn[k]) mn[k] = p[k];
            if (p[k] > mx[k]) mx[k] = p[k];
        }
    }
    printf("  %s bounds: x[%.2f..%.2f] y[%.2f..%.2f] z[%.2f..%.2f]\n",
           filename, mn[0], mx[0], mn[1], mx[1], mn[2], mx[2]);
    return true;
}

void drawMesh(const Mesh& mesh)
{
    glBegin(GL_TRIANGLES);
    for (const Vertex& v : mesh.verts) {
        glNormal3f(v.nx, v.ny, v.nz);
        glVertex3f(v.px, v.py, v.pz);
    }
    glEnd();
}