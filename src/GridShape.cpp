//
// Created by pawel on 02.06.2026.
//

#include "GridShape.h"

#include "../cmake-build-debug/_deps/harfbuzz-src/src/hb-number-parser.hh"

void GridShape::draw(sf::RenderTarget &target, sf::RenderStates states) const {

    sf::VertexArray vertexArray(sf::PrimitiveType::Lines);

    const size_t N = width_ / particleSize_;
    // const size_t M = height_ / particleSize_;

    // kolumny
    for (size_t i = 0; i < N - 1; ++i) {
        float x = particleSize_ + particleSize_ * i;

        sf::Vertex start;
        start.position = sf::Vector2f(x, 0);
        start.color = sf::Color();

        // vertexArray.append();
    }

    // target.draw()
}
