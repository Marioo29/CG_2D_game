#include "Landscape.h"
#include "ShapeGenerator.h"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include "PlayerShapeLoader.h"
#include <iostream>
#include <string>
// ======================================================
// FUNZIONI AUSILIARIE DI LANDSCAPE.CPP
//
// Il namespace anonimo contiene funzioni utilizzate
// soltanto all'interno di questo file.
//
// Non sono metodi della classe Landscape.
// Non fanno parte della sua interfaccia pubblica.
// ======================================================

namespace {
    // Una mesh e' una sequenza di triangoli non indicizzati.
    void appendVertex(MeshData& mesh, const glm::vec2& p, const glm::vec3& c) {
        mesh.vertices.insert(mesh.vertices.end(), {p.x, p.y, c.r, c.g, c.b});
    }
    void appendTriangle(MeshData& mesh, const glm::vec2& a,
                        const glm::vec2& b, const glm::vec2& c,
                        const glm::vec3& color) {
        appendVertex(mesh, a, color);
        appendVertex(mesh, b, color);
        appendVertex(mesh, c, color);
    }
    glm::mat4 model(const glm::vec2& center, const glm::vec2& size) {
        return glm::translate(glm::mat4(1.0f), glm::vec3(center, 0.0f)) *
               glm::scale(glm::mat4(1.0f), glm::vec3(size, 1.0f));
    }
}

// Calcola y(x) sul segmento del profilo che contiene x.
// E' l'interpolazione lineare: y = y0 + t*(y1-y0).
float Landscape::heightOnSlope(const std::vector<glm::vec2>& profile, float x) {
    for (std::size_t i = 1; i < profile.size(); ++i) {
        const auto& a = profile[i-1];
        const auto& b = profile[i];
        if (x >= a.x && x <= b.x) {
            const float t = (x - a.x) / (b.x - a.x);
            return a.y + t * (b.y - a.y);
        }
    }
    return profile.front().y;
}

// Genera una superficie sinusoidale nel riferimento locale.
// Sequenza: base_0, cima_0, base_1, cima_1, ...
// GL_TRIANGLE_STRIP costruisce automaticamente 2*segments triangoli.
std::vector<glm::vec2> Landscape::addMountain(
    float width, float height, float amplitude,
    float frequency, float phase, int segments,
    const glm::vec2& position, const glm::vec3& color)
{
    std::vector<glm::vec2> profile;
    if (segments < 1 || width <= 0.0f || height <= amplitude || amplitude < 0.0f)
        return profile;

    MeshData mesh;
    mesh.primitive = GL_TRIANGLE_STRIP;
    profile.reserve(static_cast<std::size_t>(segments + 1));

    for (int i = 0; i <= segments; ++i) {
        float x = width * static_cast<float>(i) / static_cast<float>(segments);
        float y = height + amplitude * std::sin(frequency * x + phase);
        profile.push_back({x, y});
        appendVertex(mesh, {x, 0.0f}, color); // vertice alla base
        appendVertex(mesh, {x, y}, color);    // vertice sul profilo
    }

    std::size_t geometry = m_scene.addGeometry(mesh);
    std::size_t instance = m_scene.addInstance(geometry);
    m_scene.instance(instance).modelMatrix =
        glm::translate(glm::mat4(1.0f), glm::vec3(position, 0.0f));
    return profile;
}

// Un albero e' formato da 1 istanza di tronco + 2 istanze
// della stessa chioma triangolare (due triangoli sovrapposti).
void Landscape::addTree(float x, float groundY, float size,
                        std::size_t trunkGeometry, std::size_t crownGeometry) {
    const float trunkH = 5.5f * size;
    const float trunkW = 1.35f * size;
    const auto trunk = m_scene.addInstance(trunkGeometry);
    m_scene.instance(trunk).modelMatrix =
        model({x, groundY + trunkH * 0.5f}, {trunkW, trunkH});

    const auto lower = m_scene.addInstance(crownGeometry);
    m_scene.instance(lower).modelMatrix =
        model({x, groundY + trunkH + 1.5f * size}, {8.0f * size, 8.0f * size});
    const auto upper = m_scene.addInstance(crownGeometry);
    m_scene.instance(upper).modelMatrix =
        model({x, groundY + trunkH + 5.0f * size}, {6.0f * size, 7.0f * size});
}


Landscape::Landscape()
{
    // Geometria condivisa dalle gradinate.
    const std::size_t standGeo = m_scene.addGeometry(
        ShapeGenerator::rectangle(1.0f, 1.0f,
            { 0.10f, 0.14f, 0.21f }));

    // Bordo chiaro di ogni gradinata.
    const std::size_t edgeGeo = m_scene.addGeometry(
        ShapeGenerator::rectangle(1.0f, 1.0f,
            { 0.24f, 0.30f, 0.39f }));

    const glm::vec2 centers[] = {
        {0.0f, 16.0f},
        {0.0f, 24.0f},
        {0.0f, 32.0f}
    };

    const glm::vec2 sizes[] = {
        {210.0f, 6.0f},
        {185.0f, 6.0f},
        {160.0f, 6.0f}
    };

    // la geometria condivisa da TUTTI i sedili
    const std::size_t seatGeo = m_scene.addGeometry(
        ShapeGenerator::rectangle(1.0f, 1.0f,
            { 0.34f, 0.43f, 0.57f }));

    for (int i = 0; i < 3; ++i)
    {
        const auto stand = m_scene.addInstance(standGeo);
        m_scene.instance(stand).modelMatrix =
            model(centers[i], sizes[i]);

        const auto edge = m_scene.addInstance(edgeGeo);
        m_scene.instance(edge).modelMatrix =
            model({ 0.0f, centers[i].y + sizes[i].y * 0.5f },
                { sizes[i].x, 1.5f });

        // sedili distribuiti lungo la gradinata
        const float spacing = 7.0f;
        const int seatCount = static_cast<int>(sizes[i].x / spacing) - 2;

        for (int j = 0; j < seatCount; ++j)
        {
            const float x = (j - (seatCount - 1) * 0.5f) * spacing;

            const auto seat = m_scene.addInstance(seatGeo);
            m_scene.instance(seat).modelMatrix =
                model({ x, centers[i].y - 0.5f }, { 4.5f, 3.0f });
        }

        // due torri con riflettori ai lati dello stadi0
        const std::size_t poleGeo = m_scene.addGeometry(
            ShapeGenerator::rectangle(1.0f, 1.0f,
                { 0.40f, 0.49f, 0.61f }));

        const std::size_t frameGeo = m_scene.addGeometry(
            ShapeGenerator::rectangle(1.0f, 1.0f,
                { 0.13f, 0.19f, 0.28f }));

        const std::size_t lightGeo = m_scene.addGeometry(
            ShapeGenerator::rectangle(1.0f, 1.0f,
                { 0.97f, 0.94f, 0.72f }));

        const float towerX[] = { -84.0f, 84.0f };

        for (int i = 0; i < 2; ++i)
        {
            // palo verticale
            const auto pole = m_scene.addInstance(poleGeo);
            m_scene.instance(pole).modelMatrix =
                model({ towerX[i], 43.0f }, { 1.7f, 18.0f });

            // struttura lampade
            const auto frame = m_scene.addInstance(frameGeo);
            m_scene.instance(frame).modelMatrix =
                model({ towerX[i], 51.0f }, { 14.0f, 5.5f });

            // 3 lampade per ciascun riflettore
            for (int j = 0; j < 3; ++j)
            {
                const float x = towerX[i] + (j - 1) * 4.3f;

                const auto light = m_scene.addInstance(lightGeo);
                m_scene.instance(light).modelMatrix =
                    model({ x, 51.0f }, { 3.5f, 3.5f });
            }
        }
        const auto pole = m_scene.addInstance(poleGeo);
        m_scene.instance(pole).modelMatrix =
            model({ -53.0f, 45.0f }, { 1.0f, 19.0f });

        // bandiera:
        MeshData flagMesh;
        std::string error;

        if (PlayerShapeLoader::load(
            "assets/stadium_flag.obj", flagMesh, error))
        {
            const auto flagGeo = m_scene.addGeometry(flagMesh);
            m_flagInstance = m_scene.addInstance(flagGeo);
            m_hasFlag = true;

            m_scene.instance(m_flagInstance).modelMatrix =
                model({ -46.0f, 49.0f }, { 16.0f, 10.0f });
        }
        else
        {
            std::cerr << error << '\n';
        }
    }

}

void Landscape::update(float dt)
{
    if (!m_hasFlag)
        return;

    m_flagTime += dt;

    const float angle = 0.08f * std::sin(m_flagTime * 2.0f);

    glm::mat4 M(1.0f);

    M = glm::translate(M, glm::vec3(-53.0f, 49.0f, 0.0f));
    M = glm::rotate(M, angle, glm::vec3(0.0f, 0.0f, 1.0f));

    M = glm::translate(M, glm::vec3(7.0f, 0.0f, 0.0f));
    M = glm::scale(M, glm::vec3(16.0f, 10.0f, 1.0f));

    m_scene.instance(m_flagInstance).modelMatrix = M;
}

void Landscape::draw(const Renderer& renderer) const {
    renderer.drawScene(m_scene);
}
void Landscape::clear() { m_scene.clear(); }
