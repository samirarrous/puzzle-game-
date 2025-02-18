/**
 * @file game_tools.h
 * @brief Game Tools.
 * @details See @ref index for further details.
 * @copyright University of Bordeaux. All rights reserved, 2024.
 *
 **/

 #ifndef __GAME_TOOLS_H__
 #define __GAME_TOOLS_H__
 #include <stdbool.h>
 #include <stdio.h>
 
 #include "game.h"
 
 /**
  * @name Game Tools
  * @{
  */
 
 /**
  * @brief Computes the solution of a given game.
  * @param g the game to solve
  * @details The game @p g is updated with the first solution found. If there are
  * no solution for this game, @p g must be unchanged.
  * @return true if a solution is found, false otherwise
  */
 bool game_solve(game g);
 
 /**
  * @brief Computes the total number of solutions of a given game.
  * @param g the game
  * @details Solutions with pieces in symmetrical positions (SEGMENT or CROSS)
  * should be counted only once.
  * @post The game @p g must be unchanged.
  * @return the number of solutions
  */
 
 uint game_nb_solutions(cgame g);
 
 
 /**
  * @}
  */
 
 #endif  // __GAME_TOOLS_H__
 