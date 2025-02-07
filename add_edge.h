#ifndef ADD_EDGE_H
#define ADD_EDGE_H

#include <stdbool.h>

#include "game.h"

/** @brief Encode a shape and an orientation into an integer code */
uint encode_shape(shape s, direction o);

/** @brief Decode an integer code into a shape and an orientation */
bool decode_shape(uint code, shape *s, direction *o);

/** @brief Add an half-edge in the direction d */
void add_half_edge(game g, uint i, uint j, direction d);

/** @brief Add an edge between two adjacent squares */
bool add_edge(game g, uint i, uint j, direction d);

#endif
