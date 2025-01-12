#include "game_ext.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_struct.h"
#include "queue.h"

void game_free(game g) {
  if (g == NULL) return;

  for (uint i = 0; i < g->nb_rows; i++) {
    free(g->shape[i]);
    free(g->direction[i]);
  }

  free(g->shape);
  free(g->direction);
  queue_free(g->toundo);
  queue_free(g->toredo);
  free(g);
}

bool game_is_wrapping(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->is_wrapping;
}

uint game_nb_cols(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->nb_cols;
}

uint game_nb_rows(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->nb_rows;
}
game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping) {
  if (nb_rows == 0 || nb_cols == 0) {
    return NULL;
  }

  game g =
      (game)malloc(sizeof(game_s));  // Allocate memory for the game structure
  if (!g) return NULL;

  // Allocate memory for the 2D array of shapes (rows and columns)
  g->shape = (shape **)malloc(nb_rows * sizeof(shape *));
  if (!g->shape) {
    free(g);
    return NULL;
  }

  // Allocate memory for the 2D array of directions (rows and columns)
  g->direction = (direction **)malloc(nb_rows * sizeof(direction *));
  if (!g->direction) {
    free(g->shape);
    free(g);
    return NULL;
  }

  // Allocate memory for each row in the 2D shape and direction arrays
  for (uint i = 0; i < nb_rows; i++) {
    g->shape[i] = (shape *)malloc(nb_cols * sizeof(shape));
    g->direction[i] = (direction *)malloc(nb_cols * sizeof(direction));
    if (!g->shape[i] || !g->direction[i]) {
      // Free allocated memory in case of failure
      for (uint j = 0; j < i; j++) {
        free(g->shape[j]);
        free(g->direction[j]);
      }
      free(g->shape);
      free(g->direction);
      free(g);
      return NULL;
    }
  }

  // Set the number of rows and columns, and other flags
  g->nb_rows = nb_rows;
  g->nb_cols = nb_cols;
  g->is_wrapping = wrapping;

  // Initialize the undo/redo queues
  g->toundo = queue_new();
  if (!g->toundo) {
    free(g->direction);
    free(g->shape);
    free(g);
    return NULL;
  }

  g->toredo = queue_new();
  if (!g->toredo) {
    queue_free(g->toundo);
    free(g->direction);
    free(g->shape);
    free(g);
    return NULL;
  }

  // Initialize the game board with default values (EMPTY for shapes, NORTH for
  // directions)
  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      game_set_piece_shape(g, i, j, EMPTY);
      game_set_piece_orientation(g, i, j, NORTH);
    }
  }

  return g;
}

<<<<<<< HEAD

game game_new_ext(uint nb_rows, uint nb_cols, shape *shapes,
                  direction *orientations, bool wrapping) {
  // Ensure shapes and orientations are not NULL
=======
game game_new_ext(uint nb_rows, uint nb_cols, shape *shapes,
                  direction *orientations, bool wrapping) {
>>>>>>> fd6f556ab2b82781c0eb69e9ebec0ef1454268cf
  assert(shapes != NULL);
  assert(orientations != NULL);

  // Validate dimensions
  if (nb_rows == 0 || nb_cols == 0) {
    free(shapes);
    free(orientations);
    return NULL;
  }

  // Create the empty game structure
  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
  if (g == NULL) {
    free(shapes);
    free(orientations);
    return NULL;
  }

  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      uint index = i * nb_cols + j;
      
      shape s = shapes[index];
      direction d = orientations[index];
      
      game_set_piece_shape(g, i, j, s);
      game_set_piece_orientation(g, i, j, d);
    }
  }

  // Free the input arrays as they are no longer needed
  free(shapes);
  free(orientations);

  return g;
}

void game_undo(game g) {
    // Check for NULL game or empty undo queue
    if (g == NULL || queue_is_empty(g->toundo)) {
        return;
    }

    // Get the last move from the undo queue
    move *last_move = queue_pop_head(g->toundo);
    if (last_move == NULL) {
        return;
    }
    
    // Create redo move
    move *redo_move = malloc(sizeof(move));
    if (redo_move == NULL) {
        free(last_move);
        return;
    }

    // Store current state in redo move
    redo_move->i = last_move->i;
    redo_move->j = last_move->j;
    redo_move->prevor = g->direction[last_move->i][last_move->j];  // Using 2D array access
    
    // Restore previous orientation
    g->direction[last_move->i][last_move->j] = last_move->prevor;  // Using 2D array access

    // Add redo move to redo queue
    queue_push_head(g->toredo, redo_move);

    free(last_move);
}

void game_redo(game g) {
  // Check if the game or redo queue is NULL or empty
  if (g == NULL || g->toredo == NULL || queue_is_empty(g->toredo)) {
    fprintf(stderr, "Aucun coup à rejouer\n");
    return;
  }

  // Pop the last undone move from the redo queue
  move *last_undone_move = queue_pop_head(g->toredo);
  if (last_undone_move == NULL) {
    fprintf(stderr, "Erreur : aucun coup disponible\n");
    return;
  }

  // Ensure the move's indices are valid
  if (last_undone_move->i >= g->nb_rows || last_undone_move->j >= g->nb_cols || last_undone_move->i < 0 || last_undone_move->j < 0) {
    fprintf(stderr, "Erreur : indices de mouvement invalides\n");
    free(last_undone_move);
    return;
  }

  // Allocate memory for the undo move
  move *undo_move = malloc(sizeof(move));
  if (undo_move == NULL) {
    fprintf(stderr, "Erreur d'allocation mémoire\n");
    free(last_undone_move);
    exit(EXIT_FAILURE); // Memory allocation failure should terminate
  }

  // Set the undo move's properties
  undo_move->i = last_undone_move->i;
  undo_move->j = last_undone_move->j;
  undo_move->prevor = g->direction[last_undone_move->i][last_undone_move->j];  // Save the current orientation

  // Restore the direction using the redo move
  g->direction[last_undone_move->i][last_undone_move->j] = last_undone_move->prevor;

  // Push the undo move onto the undo queue
  queue_push_head(g->toundo, undo_move);

  // Free the memory of the undone move
  free(last_undone_move);
}
