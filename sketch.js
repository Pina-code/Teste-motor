const imageUrls = [
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_3342.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_3346.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_3359.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_4448.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_4579.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_4580.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_4953.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_5085.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_5111.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_5245.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_5251.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_5296.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_6975.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_6992.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_7000.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_7012.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_7013.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_7020.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_7025.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_7521.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GSF_8310-2.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GabrielFerreira_2849_Fuji400_27-05__19.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GabrielFerreira_2849_Fuji400_27-05__192.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GabrielFerreira_2849_Fuji400_27-05__4.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/GabrielFerreira_2849_Fuji400_27-05__8.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/flor_karolzinha%5Bseca%5D15out24_01.jpg",
  "https://ia601702.us.archive.org/31/items/gabriel-ferreira-2849-fuji-400-27-05-34/flor_karolzinha%5Bseca%5D15out24_01frag-.jpg",
];

let loadedImages = [];
const intervalMs = 5000;
let canvas;

function preload() {
  loadedImages = imageUrls.map((url) => loadImage(url));
}

function setup() {
  canvas = createCanvas(windowWidth, windowHeight);
  colorMode(RGB, 255, 255, 255, 255);
  noLoop();

  spawnFragments();
  setInterval(spawnFragments, intervalMs);
}

function windowResized() {
  resizeCanvas(windowWidth, windowHeight);
}

function spawnFragments() {
  clear();
  background(255);

  const fragmentCount = floor(random(1, 5));

  for (let i = 0; i < fragmentCount; i++) {
    const sourceImage = random(loadedImages);
    if (!sourceImage || sourceImage.width === 0 || sourceImage.height === 0) {
      continue;
    }

    const cropWidth = floor(
      random(max(10, sourceImage.width * 0.1), sourceImage.width * 0.6)
    );
    const cropHeight = floor(
      random(max(10, sourceImage.height * 0.1), sourceImage.height * 0.6)
    );

    const sourceX = floor(random(0, sourceImage.width - cropWidth));
    const sourceY = floor(random(0, sourceImage.height - cropHeight));

    const fragment = sourceImage.get(sourceX, sourceY, cropWidth, cropHeight);

    const tintR = random(50, 255);
    const tintG = random(50, 255);
    const tintB = random(50, 255);

    const destX = random(0, max(width - cropWidth, 0));
    const destY = random(0, max(height - cropHeight, 0));

    push();
    tint(tintR, tintG, tintB);
    image(fragment, destX, destY, cropWidth, cropHeight);
    pop();
  }

  saveCanvas(canvas, `collage_${Date.now()}`, "jpg");
}
