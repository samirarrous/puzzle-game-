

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

  // Calculer la taille des cellules en fonction du nombre de colonnes/lignes
  const cellSize = Math.min(canvas.width / cols, canvas.height / rows);

  // Calculer les décalages pour centrer la grille
  const gridWidth = cols * cellSize;
  const gridHeight = rows * cellSize;
  const offsetX = (canvas.width - gridWidth) / 2;
  const offsetY = (canvas.height - gridHeight) / 2;

  ctx.clearRect(0, 0, canvas.width, canvas.height); // Effacer le canevas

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
          // Calculer la position avec le décalage
          const x = col * cellSize + offsetX;
          const y = row * cellSize + offsetY;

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


function handleClick(event) {
  if (!game) return;

  const canvas = document.getElementById('GameCanva');
  const rect = canvas.getBoundingClientRect();
  const rows = Module._nb_rows(game);
  const cols = Module._nb_cols(game);

  // Calculer la taille des cellules en fonction du nombre de colonnes/lignes
  const cellSize = Math.min(canvas.width / cols, canvas.height / rows);

  // Calculer les décalages pour centrer la grille
  const gridWidth = cols * cellSize;
  const gridHeight = rows * cellSize;
  const offsetX = (canvas.width - gridWidth) / 2;
  const offsetY = (canvas.height - gridHeight) / 2;

  // Calculer les coordonnées du clic par rapport au canevas
  const x = event.clientX - rect.left;
  const y = event.clientY - rect.top;

  // Soustraire les décalages pour obtenir les coordonnées relatives à la grille
  const gridX = x - offsetX;
  const gridY = y - offsetY;

  // Vérifier si le clic est dans les limites de la grille
  if (gridX < 0 || gridY < 0 || gridX >= gridWidth || gridY >= gridHeight) {
    console.log("Clic en dehors de la grille");
    return;
  }

  // Calculer la ligne et la colonne cliquées
  const col = Math.floor(gridX / cellSize);
  const row = Math.floor(gridY / cellSize);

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
  alert(" Bravo ! Vous avez gagné !");
 
  // Libération de la mémoire
  if (game !== null) {
    Module._delete(game);
    game = null;
  }
  window.location.href = window.location.pathname + '?forceRefresh=' + new Date().getTime();
}



function restartbutton(){
  Module._restart(game);
  drawGame(game);

}

function undobutton(){
  Module._undo(game);
  drawGame(game);
}

function redobutton(){
  Module._redo(game);
  drawGame(game);
}

function solvebutton(){
  Module._solve(game);
  drawGame(game);
  onGameWon();
}

function randInt(min, max) {
  return Math.floor(Math.random() * (max - min + 1)) + min;
}

function randombutton() {
  const difficultyText = document.getElementById("dif");
  const difficultySelect = document.getElementById("Difficulty");
  const difficulty = difficultySelect.value.toLowerCase(); // récupérer easy/medium/hard
  difficultyText.innerHTML = `Jeu Actuel : <b>${difficulty}</b>`;
  console.log(difficultyText);

  let nb_rows, nb_cols, wrapping, nb_empty, nb_extra;

  // Définir les paramètres en fonction de la difficulté
  switch (difficulty) {
    case "easy":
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

  // Supprimer l'ancien jeu s'il existe
  if (game !== null) {
    Module._delete(game);
    game = null;
  }

  // Créer un nouveau jeu avec les bons paramètres
  game = Module._new_random(nb_rows, nb_cols, wrapping, nb_empty, nb_extra);
  Module._restart(game);
  drawGame(game);
}

