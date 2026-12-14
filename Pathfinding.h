#pragma once
#include "Snake.h"

Route FindRoute(const Snake& game, Cell goal);
Route FindRoute(const Snake& game, Cell goal, bool weighted);
