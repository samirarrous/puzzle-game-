let game = null;

// Mapping des formes + orientations → noms de fichiers image
const pieceImages = {
  1: ['end.png', 'endc.png', 'endp.png', 'endpc.png'], // Added endp.png for shape 1
  2: ['seg.png', 'segc.png'],
  3: ['corner.png', 'cornerc.png'],
  4: ['t.png', 'tc.png'],
  5: ['cross.png', 'crossc.png'],
};

// Dictionnaire pour stocker les objets Image chargés
const loadedImages = {};

function preloadImages(callback) {
  let toLoad = 0;

  for (const variants of Object.values(pieceImages)) {
    for (const filename of variants) {
      if (!loadedImages[filename]) {
        toLoad++;
        const img = new Image();
        img.src = `images/${filename}`;
        img.onload = () => {
          toLoad--;
          if (toLoad === 0) callback();
        };
        loadedImages[filename] = img;
      }
    }
  }
}

function drawGame(g) {
  const canvas = document.getElementById('GameCanva');
  const ctx = canvas.getContext('2d');

  const rows = Module._nb_rows(g);
  const cols = Module._nb_cols(g);

  const cellSize = Math.min(canvas.width / cols, canvas.height / rows);
  const gridWidth = cols * cellSize;
  const gridHeight = rows * cellSize;
  const offsetX = (canvas.width - gridWidth) / 2;
  const offsetY = (canvas.height - gridHeight) / 2;

  ctx.clearRect(0, 0, canvas.width, canvas.height);
  

  let sourceDrawn = false;
  const isGameWon = Module._won(g); // Check if the game is won

  for (let row = 0; row < rows; row++) {
    for (let col = 0; col < cols; col++) {
      const shape = Module._get_piece_shape(g, row, col);
      const orientation = Module._get_piece_orientation(g, row, col);

      if (shape !== 0) {
        // Determine base image name
        let baseName = pieceImages[shape][0].replace('.png', '');
        // Use "c" variant if game is won, otherwise use standard
        const imageName = isGameWon ? `${baseName}c.png` : `${baseName}.png`;
        const img = loadedImages[imageName];

        if (img) {
          const x = col * cellSize + offsetX;
          const y = row * cellSize + offsetY;

          // Draw the base piece image (rotated)
          ctx.save();
          ctx.translate(x + cellSize / 2, y + cellSize / 2);
          const angle = (orientation * Math.PI) / 2;
          ctx.rotate(angle);
          ctx.drawImage(img, -cellSize / 2, -cellSize / 2, cellSize, cellSize);
          ctx.restore();

          // Draw endp.png or endpc.png on top for shape 1 (fixed, no rotation)
          if (shape === 1) {
            const endpImageName = isGameWon ? 'endpc.png' : 'endp.png';
            const endpImg = loadedImages[endpImageName];
            if (endpImg) {
              ctx.drawImage(endpImg, x, y, cellSize, cellSize);
            }
          }
        }
      }
    }
  }
}

function handleClick(event) {
  if (!game) return;

  const canvas = document.getElementById('GameCanva');
  const rect = canvas.getBoundingClientRect();
  const rows = Module._nb_rows(game);
  const cols = Module._nb_cols(game);
  const cellSize = Math.min(canvas.width / cols, canvas.height / rows);
  const gridWidth = cols * cellSize;
  const gridHeight = rows * cellSize;
  const offsetX = (canvas.width - gridWidth) / 2;
  const offsetY = (canvas.height - gridHeight) / 2;

  const x = event.clientX - rect.left;
  const y = event.clientY - rect.top;
  const gridX = x - offsetX;
  const gridY = y - offsetY;

  if (gridX < 0 || gridY < 0 || gridX >= gridWidth || gridY >= gridHeight) {
    console.log("Clic en dehors de la grille");
    return;
  }

  const col = Math.floor(gridX / cellSize);
  const row = Math.floor(gridY / cellSize);

  const shape = Module._get_piece_shape(game, row, col);
  const orientationBefore = Module._get_piece_orientation(game, row, col);

  console.log(`🧩 Clicked on piece at row ${row}, col ${col}`);
  console.log(`   → Shape: ${shape}, Orientation: ${orientationBefore}`);

  if (shape !== 0) {
    Module._play_move(game, row, col, 1);
    const orientationAfter = Module._get_piece_orientation(game, row, col);
    console.log(`   → New Orientation: ${orientationAfter}`);
    drawGame(game);
    // Check if the game is won after the move
    if (Module._won(game)) {
      drawGame(game);
      onGameWon(); // Trigger the win alert and reset
    }
  }
}

Module.onRuntimeInitialized = () => {
  preloadImages(() => {
    console.log("Images chargées, initialisation du jeu...");
    game = Module._new_default();
    drawGame(game);
  });
};

document.addEventListener("DOMContentLoaded", () => {
  const canvas = document.getElementById('GameCanva');
  canvas.addEventListener('click', handleClick);

  document.addEventListener('keydown', (e) => {
    if (e.code === 'Numpad0') {
      console.log("Touche Numpad 0 pressée → victoire simulée !");
      onGameWon();
    }
  });

  const difficultySelect = document.getElementById("Difficulty");
  difficultySelect.addEventListener("change", () => {
    console.log("value changed");
    randombutton();
  });
});

function onGameWon() {
  drawGame(game)
  alert(" Bravo ! Vous avez gagné !");
}

function restartbutton() {
  Module._restart(game);
  drawGame(game);
}

function undobutton() {
  Module._undo(game);
  drawGame(game);
}

function redobutton() {
  Module._redo(game);
  drawGame(game);
}

function solvebutton() {
  Module._solve(game);
  drawGame(game);
  if (Module._won(game)) {
    onGameWon(); // Trigger the win alert and reset
  }

}

function randInt(min, max) {
  return Math.floor(Math.random() * (max - min + 1)) + min;
}

function randombutton() {
  const difficultyText = document.getElementById("dif");
  const difficultySelect = document.getElementById("Difficulty");
  const difficulty = difficultySelect.value.toLowerCase();
  difficultyText.innerHTML = `Jeu Actuel : <b>${difficulty}</b>`;
  console.log(difficultyText);

  let nb_rows, nb_cols, wrapping, nb_empty, nb_extra;

  switch (difficulty) {
    case "easy ":
      nb_rows = randInt(3, 5);
      nb_cols = randInt(3, 5);
      wrapping = 0;
      nb_empty = randInt(0, 1);
      nb_extra = 0;
      break;
    case "medium":
      nb_rows = randInt(6, 8);
      nb_cols = randInt(6, 8);
      wrapping = randInt(0, 1);
      nb_empty = randInt(2, 4);
      nb_extra = randInt(1, 2);
      break;
    case "hard":
      nb_rows = randInt(9, 12);
      nb_cols = randInt(9, 12);
      wrapping = 1;
      nb_empty = randInt(4, 6);
      nb_extra = randInt(3, 5);
      break;
    default:
      console.error("Difficulté non reconnue. Utilisation du niveau 'easy'.");
      nb_rows = randInt(3, 5);
      nb_cols = randInt(3, 5);
      wrapping = 0;
      nb_empty = randInt(0, 1);
      nb_extra = 0;
      break;
  }

  if (game !== null) {
    Module._delete(game);
    game = null;
  }

  game = Module._new_random(nb_rows, nb_cols, wrapping, nb_empty, nb_extra);
  Module._restart(game);
  drawGame(game);
}