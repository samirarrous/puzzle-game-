// Variable globale pour l'état du jeu
let game = null;


// Mapping des pièces (shape + orientation → caractère)
const _square2str = [
  [" ", " ", " ", " "],      // empty
  ["^", ">", "v", "<"],      // endpoint
  ["|", "-", "|", "-"],      // segment
  ["└", "┌", "┐", "┘"],      // corner
  ["┴", "├", "┬", "┤"],      // tee
  ["+", "+", "+", "+"],      // cross
];

function square2str(s, o) {
  return _square2str[s][o];
}

// Fonction d'affichage du jeu dans le canvas
function drawGame(g) {
  const canvas = document.getElementById('GameCanva');
  const ctx = canvas.getContext('2d');

  const rows = Module._nb_rows(g);
  const cols = Module._nb_cols(g);
  const cellSize = canvas.width / cols;

  ctx.clearRect(0, 0, canvas.width, canvas.height);
  ctx.font = `${cellSize * 0.8}px monospace`;
  ctx.textAlign = "center";
  ctx.textBaseline = "middle";

  for (let row = 0; row < rows; row++) {
    for (let col = 0; col < cols; col++) {
      const s = Module._get_piece_shape(g, row, col);
      const o = Module._get_piece_orientation(g, row, col);
      const char = square2str(s, o);

      ctx.fillText(char, col * cellSize + cellSize / 2, row * cellSize + cellSize / 2);
    }
  }
}

// Fonction qui joue un coup en fonction de la position cliquée sur le canvas
function handleClick(event) {
  if (!game) return;  // Si l'état du jeu n'est pas encore initialisé, on quitte
  const canvas = document.getElementById('GameCanva');
  const rect = canvas.getBoundingClientRect();
  const cellSize = canvas.width / Module._nb_cols(game);  // Taille des cellules

  const x = event.clientX - rect.left;
  const y = event.clientY - rect.top;

  const col = Math.floor(x / cellSize);
  const row = Math.floor(y / cellSize);

  // Récupérer la forme et l'orientation de la pièce à la position cliquée
  const pieceShape = Module._get_piece_shape(game, row, col);
  const pieceOrientation = Module._get_piece_orientation(game, row, col);

  // Log de la pièce cliquée
  console.log(`Clicked on piece at (${row}, ${col}) - Shape: ${pieceShape}, Orientation: ${pieceOrientation}`);

  if (pieceShape !== 0) {  // Si la case n'est pas vide
    console.log(`Playing move at (${row}, ${col}) to the right`);
   
    // Appel de la fonction déjà existante pour jouer le coup vers la droite
    Module._play_move(game, row, col,1);  // Vérifie que cette fonction fait ce que tu attends

    drawGame(game);     

    if(Module._won(game)){
      Game_Win();
      return;
    }
  } else {
    console.log(`Clicked on an empty cell at (${row}, ${col})`);
  }
}

// Ajoute l'écouteur d'événement de clic sur le canvas
const canvas = document.getElementById('GameCanva');
canvas.addEventListener('click', handleClick);

// Initialisation du jeu une fois le module WebAssembly chargé
Module.onRuntimeInitialized = () => {
  console.log("WebAssembly runtime initialized");
  game = Module._new_default();  // Crée un état de jeu par défaut
  
  if (game) {
    console.log("Game initialized successfully");
    drawGame(game);               // Affiche le jeu dans le canvas
  } else {
    console.error("Failed to initialize game");
  }


  document.getElementById("shuffle").onclick = function() {
    Module._restart(game)
    drawGame(game);
    console.log("game shuffled");
  }
  function Game_Win(){
    console.log("Jeu gagné !");
    //inclure une popup de victoire 
  }
  
  document.getElementById("undo").onclick = function () {
    Module._undo(game);
    drawGame(game);
  };
  
  document.getElementById("redo").onclick = function (){
  Module._redo(game);
  drawGame(game);
  }
  
  document.getElementById("solve").onclick = function () {
  Module._solve(game);
  drawGame(game);
  }
  
  document.getElementById("random").onclick = function() {
  game = Module._new_random(5, 5, true, 3, 2);
  drawGame(game);
  }
  
  
  Update();                     // Boucle de mise à jour si nécessaire
};

// Fonction de mise à jour (si nécessaire pour l'animation)
function Update() {
  requestAnimationFrame(Update);
}


