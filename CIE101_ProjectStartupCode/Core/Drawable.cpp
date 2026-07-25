#include "Drawable.h"

Drawable::Drawable(Game* r_pGame, point r_point, int r_width, int r_height)
{
	pGame = r_pGame;
	RefPoint = r_point;
	width = r_width;
	height = r_height;
}

int Drawable::getLeft() const
{
	return RefPoint.x;
}

int Drawable::getTop() const
{
	return RefPoint.y;
}

int Drawable::getRight() const
{
	return RefPoint.x + width;
}

int Drawable::getBottom() const
{
	return RefPoint.y + height;
}

point Drawable::getRefPoint() const
{
	return RefPoint;
}

void Drawable::setRefPoint(point p)
{
	RefPoint = p;
}
