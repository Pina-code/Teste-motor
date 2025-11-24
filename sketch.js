// Sketch que recorta fragmentos aleatórios de imagens hospedadas no archive.org
// e reposiciona os recortes em pontos aleatórios da tela.

let archiveImages = [];
const archiveLinks = [
  // Coleção de imagens estáticas no archive.org
  "https://archive.org/download/horse-1/horse-1.jpg",
  "https://archive.org/download/beach-waves-1/beach-waves-1.jpg",
  "https://archive.org/download/flowers-1/flowers-1.jpg",
];

const minCrop = 60; // tamanho mínimo do recorte em px

function preload() {
  archiveImages = archiveLinks.map((url) => loadImage(url));
}

function setup() {
  createCanvas(windowWidth, windowHeight);
  frameRate(2); // dois recortes por segundo
  noStroke();
  background(13, 13, 18);
}

function windowResized() {
  resizeCanvas(windowWidth, windowHeight);
  background(13, 13, 18);
}

function draw() {
  // evita tentar usar imagens que ainda não carregaram
  const loadedImages = archiveImages.filter((img) => img.width > 0 && img.height > 0);
  if (loadedImages.length === 0) {
    return;
  }

  const img = random(loadedImages);

  const cropW = random(minCrop, img.width * 0.6);
  const cropH = random(minCrop, img.height * 0.6);
  const sx = random(0, img.width - cropW);
  const sy = random(0, img.height - cropH);

  const dx = random(0, width - cropW);
  const dy = random(0, height - cropH);

  // pinta um fundo translúcido para deixar um rastro suave dos recortes anteriores
  fill(13, 13, 18, 25);
  rect(0, 0, width, height);

  image(img, dx, dy, cropW, cropH, sx, sy, cropW, cropH);
}
