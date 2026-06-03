//
// Created by pawel on 02.06.2026.
//

#include "GridShape.h"

#include "../../cmake-build-debug/_deps/harfbuzz-src/src/hb-number-parser.hh"

void GridShape::draw(sf::RenderTarget &target, sf::RenderStates states) const {

    sf::VertexArray vertexArray(sf::PrimitiveType::Lines);

    const size_t N = width_ / particleSize_;
    const size_t M = height_ / particleSize_;

    int R, G, B;
    R = G = B = 20;

    // kolumny
    for (size_t i = 0; i < N - 1; ++i) {
        float x = static_cast<float>(particleSize_) + static_cast<float>(particleSize_) * i;

        sf::Vertex start;
        start.position = sf::Vector2f(x, 0);
        start.color = sf::Color(R, G, B);
        vertexArray.append(start);

        sf::Vertex end;
        end.position = sf::Vector2f(x, static_cast<float>(height_));
        end.color = sf::Color(R, G, B);
        vertexArray.append(end);
    }

    // wiersze
    for (size_t i = 0; i < M - 1; ++i) {
        float y = static_cast<float>(particleSize_) + static_cast<float>(particleSize_) * i;

        sf::Vertex start;
        start.position = sf::Vector2f(0, y);
        start.color = sf::Color(R, G, B);
        vertexArray.append(start);

        sf::Vertex end;
        end.position = sf::Vector2f(static_cast<float>(width_), y);
        end.color = sf::Color(R, G, B);
        vertexArray.append(end);
    }

    target.draw(vertexArray);
}
