#pragma once
#include "course.hpp"
using namespace course;

struct Mesh 
{
    GLuint vao=0,vbo=0,ebo=0;
    GLsizei indexCount=0;
    Mesh()=default;
    Mesh(const Mesh&)=delete; 
    Mesh& operator=(const Mesh&)=delete;
    ~Mesh()
    {
        glDeleteVertexArrays(1,&vao);
        glDeleteBuffers(1,&vbo);
        glDeleteBuffers(1,&ebo);
    }
};

inline std::vector<Vertex> houseVertices()
{
    return {
        {-.6f,  .2f, 1.f, .3f, .3f},
        { .6f,  .2f, 1.f, .3f, .3f},
        {  0.f, .6f, 1.f, .3f, .3f},

        {-.5f, -.6f, .9f, .8f, .6f},
        { .5f, -.6f, .9f, .8f, .6f},
        { .5f,  .2f, .9f, .8f, .6f},
        {-.5f,  .2f, .9f, .8f, .6f},

        {-.15f, -.6f, .5f, .3f, .1f},
        { .15f, -.6f, .5f, .3f, .1f},
        { .15f, -.2f, .5f, .3f, .1f},
        {-.15f, -.2f, .5f, .3f, .1f},

        {-.43f, -.12f, .3f, .7f, 1.f},
        {-.23f, -.12f, .3f, .7f, 1.f},
        {-.23f,  .08f, .3f, .7f, 1.f},
        {-.43f,  .08f, .3f, .7f, 1.f}
    };
}
inline std::vector<unsigned> houseIndices()
{
    return { 
        0, 1, 2,

        3, 4, 5,
        3, 5, 6,

        7, 8, 9,
        7, 9, 10,

        11, 12, 13,
        11, 13, 14 };
}
inline void createMesh(Mesh& mesh,const std::vector<Vertex>& vertices,const std::vector<unsigned>& indices)
{
    require(mesh.vao==0,"Create each immutable mesh only once");
    if(vertices.empty()||indices.empty())
        return;
    
    glCreateBuffers(1, &mesh.vbo);
    
    glNamedBufferStorage(
        mesh.vbo,
        vertices.size() * sizeof(Vertex),
        vertices.data(),
        0
    );

    glCreateBuffers(1, &mesh.ebo);

    glNamedBufferStorage(
        mesh.ebo,
        indices.size() * sizeof(unsigned),
        indices.data(),
        0
    );

    glCreateVertexArrays(1, &mesh.vao);

    glVertexArrayVertexBuffer(
        mesh.vao,
        0,
        mesh.vbo,
        0,
        sizeof(Vertex)
    );

    glVertexArrayElementBuffer(mesh.vao,mesh.ebo);

    glVertexArrayAttribFormat(
        mesh.vao,
        0,
        2,
        GL_FLOAT,
        GL_FALSE,
        0 * sizeof(float)
    );

    glVertexArrayAttribBinding(mesh.vao, 0, 0);
    glEnableVertexArrayAttrib(mesh.vao, 0);

    glVertexArrayAttribFormat(
        mesh.vao,
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        2 * sizeof(float)
    );

    glVertexArrayAttribBinding(mesh.vao, 1, 0);
    glEnableVertexArrayAttrib(mesh.vao, 1);

    mesh.indexCount=GLsizei(indices.size());
}
inline void drawMesh(const Mesh& mesh)
{
    if(!mesh.vao)
        return;

    glBindVertexArray(mesh.vao);

    glDrawElements(
        GL_TRIANGLES,
        mesh.indexCount,
        GL_UNSIGNED_INT,
        nullptr
    );
}
