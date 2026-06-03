//
// Created by pawel on 02.06.2026.
//

#include <SFML/Graphics.hpp>

#ifndef CMAKESFMLPROJECT_GRIDSHAPE_H
#define CMAKESFMLPROJECT_GRIDSHAPE_H


class GridShape : public sf::Drawable{
public:
    GridShape(const unsigned& width, const unsigned& height, const double& particleSize) : width_(width),
        height_(height),
        particleSize_(particleSize) {};
private:
    const unsigned int width_;
    const unsigned int height_;
    const double particleSize_;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};


#endif //CMAKESFMLPROJECT_GRIDSHAPE_H