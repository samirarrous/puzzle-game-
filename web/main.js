

let game = null;

// Mapping des formes + orientations → noms de fichiers image
const pieceImages = {
  1: ['endp.png', 'endpc.png'],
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
  const cellSize = canvas.width / cols;

  ctx.clearRect(0, 0, canvas.width, canvas.height);

  let sourceDrawn = false; // Pour afficher endpc.png uniquement sur le premier endpoint

  for (let row = 0; row < rows; row++) {
    for (let col = 0; col < cols; col++) {
      const shape = Module._get_piece_shape(g, row, col);
      const orientation = Module._get_piece_orientation(g, row, col);

      if (shape !== 0) {
        let baseName = pieceImages[shape][0].replace('.png', '');

        // Le premier endpoint devient la source affichée
        if (shape === 1 && !sourceDrawn) {
          baseName = "endpc"; // variante alimentée
          sourceDrawn = true;
        }

        const imageName = `${baseName}.png`;
        const img = loadedImages[imageName];

        if (img) {
          const x = col * cellSize;
          const y = row * cellSize;

          ctx.save();
          ctx.translate(x + cellSize / 2, y + cellSize / 2);
          const angle = shape === 1 ? 0 : (orientation * Math.PI) / 2;
          ctx.rotate(angle);
          ctx.drawImage(img, -cellSize / 2, -cellSize / 2, cellSize, cellSize);
          ctx.restore();
        }
      }
    }
  }
}


// Gestion du clic pour tourner une pièce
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
  const orientationBefore = Module._get_piece_orientation(game, row, col);

  console.log(`🧩 Clicked on piece at row ${row}, col ${col}`);
  console.log(`   → Shape: ${shape}, Orientation: ${orientationBefore}`);

  // Les endpoints ne tournent pas
  if (shape !== 0 && shape !== 1) {
    Module._play_move(game, row, col, 1); // 1 = 90° clockwise
    const orientationAfter = Module._get_piece_orientation(game, row, col);
    console.log(`   → New Orientation: ${orientationAfter}`);
    drawGame(game);
  }
}

// Initialisation automatique une fois Wasm prêt
Module.onRuntimeInitialized = () => {
  preloadImages(() => {
    console.log("Images chargées, initialisation du jeu...");
    game = Module._new_default();
    drawGame(game);
  });
};

// Attacher l’écouteur de clic une fois le DOM prêt
document.addEventListener("DOMContentLoaded", () => {
  const canvas = document.getElementById('GameCanva');
  canvas.addEventListener('click', handleClick);
  document.addEventListener('keydown', (e) => {
    if (e.code === 'Numpad0') {
      console.log("Touche Numpad 0 pressée → victoire simulée !");
      onGameWon();
    }
  });
});

function onGameWon(){
  alert("🎉 Bravo ! Vous avez gagné !");
  
  // Libération de la mémoire
  if (game !== null) {
    Module._delete(game);
    game = null;
  }
}
