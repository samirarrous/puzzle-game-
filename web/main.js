let game = null;

// Mapping des formes + orientations → noms de fichiers image
const pieceImages = {
  1: ['endp.png', 'endp.png', 'endp.png', 'endp.png'],
  2: ['seg.png', 'seg.png', 'seg.png', 'seg.png'],
  3: ['corner.png', 'corner.png', 'corner.png', 'corner.png'],
  4: ['t.png', 't.png', 't.png', 't.png'],
  5: ['cross.png', 'cross.png', 'cross.png', 'cross.png'],
};


// Dictionnaire pour stocker les objets Image chargés
const loadedImages = {};

// Chargement asynchrone des images
function preloadImages(callback) {
  let toLoad = 0;

  for (const variants of Object.values(pieceImages)) {
    for (const filename of variants) {
      if (!loadedImages[filename]) {
        toLoad++;
        const img = new Image();
        img.src = `images/${filename}`; // <-- Assure-toi que les fichiers sont là
        img.onload = () => {
          toLoad--;
          if (toLoad === 0) callback();
        };
        loadedImages[filename] = img;
      }
    }
  }
}

// Fonction de dessin du jeu dans le canvas
function drawGame(g) {
  const canvas = document.getElementById('GameCanva');
  const ctx = canvas.getContext('2d');

  const rows = Module._nb_rows(g);
  const cols = Module._nb_cols(g);
  const cellSize = canvas.width / cols;

  ctx.clearRect(0, 0, canvas.width, canvas.height);

  for (let row = 0; row < rows; row++) {
    for (let col = 0; col < cols; col++) {
      const shape = Module._get_piece_shape(g, row, col);
      const orientation = Module._get_piece_orientation(g, row, col);

      if (shape !== 0) {
        const imageName = pieceImages[shape][0]; // On prend l’unique image pour le type
        const img = loadedImages[imageName];

        if (img) {
          const x = col * cellSize;
          const y = row * cellSize;

          // Enregistrer l’état du canvas
          ctx.save();

          // Déplacer le point de rotation au centre de la cellule
          ctx.translate(x + cellSize / 2, y + cellSize / 2);

          // Appliquer la rotation selon l’orientation (0 = 0°, 1 = 90°, ...)
          ctx.rotate((orientation * Math.PI) / 2);

          // Dessiner l’image centrée et tournée
          ctx.drawImage(img, -cellSize / 2, -cellSize / 2, cellSize, cellSize);

          // Restaurer l’état initial du canvas
          ctx.restore();
        }
      }
    }
  }
}

// Clic sur une pièce = jouer un coup
function handleClick(event) {
  if (!game) return;

  const canvas = document.getElementById('GameCanva');
  const rect = canvas.getBoundingClientRect();
  const cellSize = canvas.width / Module._nb_cols(game);

  const x = event.clientX - rect.left;
  const y = event.clientY - rect.top;

  const col = Math.floor(x / cellSize);
  const row = Math.floor(y / cellSize);

  const shape = Module._get_piece_shape(game, row, col);
  const orientation = Module._get_piece_orientation(game, row, col);

  console.log(`🧩 Clicked on piece at row ${row}, col ${col}`);
  console.log(`   → Shape: ${shape}, Orientation: ${orientation}`);

  if (shape !== 0) {
    Module._play_move(game, row, col); // appel logique
    drawGame(game);                    // mise à jour visuelle
  }
}

// Fonction de résolution automatique NE MARCHE PAS POUR L'INSTANT A LAIDE SAMIR
function solve() {
  if (game) {
    const solved = Module._solve(game);
    if (solved) {
      console.log("Game solved!");
      drawGame(game);
    } else {
      console.log("No solution found.");
    }
  }
}

// Mélanger le jeu
function shuffle() {
  if (game) {
    Module._restart(game);  // Appelle la fonction C
    drawGame(game);
  }
}

// Boucle de mise à jour (inutile si pas d’animation)
function Update() {
  requestAnimationFrame(Update);
}

// Chargement du module Wasm et initialisation
Module.onRuntimeInitialized = () => {
  preloadImages(() => {
    console.log("Images loaded, initializing game...");
    game = Module._new_default();
    drawGame(game);
    Update();
  });
};

// Ajouter l'écouteur de clic
document.addEventListener("DOMContentLoaded", () => {
  const canvas = document.getElementById('GameCanva');
  canvas.addEventListener('click', handleClick);
});
