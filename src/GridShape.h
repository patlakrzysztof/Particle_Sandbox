//
// Created by pawel on 02.06.2026.
//

#include <SFML/Graphics.hpp>

#ifndef CMAKESFMLPROJECT_GRIDSHAPE_H
#define CMAKESFMLPROJECT_GRIDSHAPE_H


class GridShape : public sf::Drawable{
public:
    GridShape(int width, int height, int particleSize) : width_(width),
        height_(height),
        particleSize_(particleSize) {};
private:
    int width_;
    int height_;
    int particleSize_;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};


#endif //CMAKESFMLPROJECT_GRIDSHAPE_H