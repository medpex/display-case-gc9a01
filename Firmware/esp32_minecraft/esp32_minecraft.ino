/*
 * MINECRAFT BLOCK  -  ESP32-C3 Super Mini + GC9A01 (240x240 round)
 * A floating, slowly spinning Minecraft grass block: textured 3D cube
 * (grass top, dirt sides with a green overhang row), pixel-noise texture,
 * back-face culled, painter-sorted. Flicker-free canvas. No WiFi.
 *
 * Mini textured-cube renderer: each visible face is an N x N grid of
 * texels, each texel a rotated+projected quad filled as two triangles.
 *
 * Wiring: SCK=4  MOSI=6  RST=5  DC=7  CS=10  VCC=3V3  GND=GND  (BLK=3V3)
 * Flash: arduino-cli compile --upload -p <port> \
 *   --fqbn "esp32:esp32:esp32c3:CDCOnBoot=cdc,FlashSize=4M" esp32_minecraft
 */
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>
#include <SPI.h>
#include <math.h>

#define TFT_SCK 4
#define TFT_MOSI 6
#define TFT_RST 5
#define TFT_DC  7
#define TFT_CS  10

#define CX 120
#define CY 120
#define TEX_N 8                   // texels per face edge
#define CAM_Z 5.0f                // camera distance (units)
#define FOV 240.0f                // projection scale
#define TILT 0.62f                // fixed forward tilt (reveals the top)
#define SPIN 0.015f               // spin per frame (rad)
#define OVERHANG 2                // grass rows on the side faces (from top)

// face texture type
#define T_TOP  0
#define T_SIDE 1
#define T_DIRT 2

Adafruit_GC9A01A tft(TFT_CS, TFT_DC, TFT_RST);
GFXcanvas16 cv(240, 240);

// grass / dirt palettes (RGB565), dark -> light
const uint16_t GRASS[4] = {0x2A63, 0x3AE3, 0x5445, 0x6D07};
const uint16_t DIRT[4]  = {0x6A66, 0x7AC7, 0x8308, 0x9389};

// cube corners (+/-1)
const float V[8][3] = {
  {-1,-1,-1},{ 1,-1,-1},{ 1,-1, 1},{-1,-1, 1},   // bottom (y=-1)
  {-1, 1,-1},{ 1, 1,-1},{ 1, 1, 1},{-1, 1, 1}    // top    (y=+1)
};

// faces: 4 corner indices as [BL,BR,TR,TL] (v=0 bottom -> v=1 top), type, normal
struct Face { int idx[4]; int type; float nx, ny, nz; };
const Face FACES[6] = {
  {{3,2,6,7}, T_SIDE,  0, 0, 1},   // +Z front
  {{1,0,4,5}, T_SIDE,  0, 0,-1},   // -Z back
  {{2,1,5,6}, T_SIDE,  1, 0, 0},   // +X right
  {{0,3,7,4}, T_SIDE, -1, 0, 0},   // -X left
  {{7,6,5,4}, T_TOP,   0, 1, 0},   // +Y top (grass)
  {{0,1,2,3}, T_DIRT,  0,-1, 0}    // -Y bottom (dirt)
};

float ay = 0;

static uint16_t texColor(int type, int i, int j) {
  uint8_t shade = (uint8_t)((i * 131 + j * 57 + type * 17) & 3);
  if (type == T_TOP)  return GRASS[shade];
  if (type == T_DIRT) return DIRT[shade];
  if (j >= TEX_N - OVERHANG) return GRASS[shade];   // side: green overhang on top rows
  return DIRT[shade];
}

// rotate a vector by TILT (X) after ay (Y); camera looks down -Z, cam at +Z
static void rot(float x, float y, float z, float &ox, float &oy, float &oz) {
  float cyr = cosf(ay), syr = sinf(ay), cxr = cosf(TILT), sxr = sinf(TILT);
  float x1 =  x * cyr + z * syr;
  float z1 = -x * syr + z * cyr;
  ox = x1;
  oy = y * cxr - z1 * sxr;
  oz = y * sxr + z1 * cxr;
}

static void project(float x, float y, float z, int &sx, int &sy) {
  float f = FOV / (CAM_Z - z);
  sx = (int)(CX + x * f);
  sy = (int)(CY - y * f);               // screen y grows downward
}

void setup() {
  SPI.begin(TFT_SCK, -1, TFT_MOSI, -1);
  tft.begin(); tft.setRotation(0); tft.fillScreen(0x0000);
}

void loop() {
  cv.fillScreen(0x0000);

  // rotate all corners once
  float rx[8], ry[8], rz[8];
  for (int i = 0; i < 8; i++) rot(V[i][0], V[i][1], V[i][2], rx[i], ry[i], rz[i]);

  // visible faces sorted far -> near (painter)
  int order[6], nVis = 0;
  float depth[6];
  for (int fi = 0; fi < 6; fi++) {
    float nx, ny, nz;
    rot(FACES[fi].nx, FACES[fi].ny, FACES[fi].nz, nx, ny, nz);
    if (nz <= 0.05f) continue;                       // back-face cull
    float zc = 0; for (int k = 0; k < 4; k++) zc += rz[FACES[fi].idx[k]];
    order[nVis] = fi; depth[nVis] = zc; nVis++;
  }
  for (int a = 0; a < nVis - 1; a++)                 // insertion sort by depth asc
    for (int b = a + 1; b < nVis; b++)
      if (depth[b] < depth[a]) {
        float td = depth[a]; depth[a] = depth[b]; depth[b] = td;
        int to = order[a]; order[a] = order[b]; order[b] = to;
      }

  for (int o = 0; o < nVis; o++) {
    const Face &F = FACES[order[o]];
    float c[4][3];                                      // rotated corner coords
    for (int k = 0; k < 4; k++) { c[k][0] = rx[F.idx[k]]; c[k][1] = ry[F.idx[k]]; c[k][2] = rz[F.idx[k]]; }

    for (int j = 0; j < TEX_N; j++) {
      for (int i = 0; i < TEX_N; i++) {
        float u0 = (float)i / TEX_N, u1 = (float)(i + 1) / TEX_N;
        float v0 = (float)j / TEX_N, v1 = (float)(j + 1) / TEX_N;
        int sx[4], sy[4];
        float uu[4] = {u0, u1, u1, u0}, vv[4] = {v0, v0, v1, v1};  // BL,BR,TR,TL
        for (int p = 0; p < 4; p++) {
          float u = uu[p], v = vv[p];
          // bilinear over corners BL,BR,TR,TL
          float px = (1 - u) * (1 - v) * c[0][0] + u * (1 - v) * c[1][0] + u * v * c[2][0] + (1 - u) * v * c[3][0];
          float py = (1 - u) * (1 - v) * c[0][1] + u * (1 - v) * c[1][1] + u * v * c[2][1] + (1 - u) * v * c[3][1];
          float pz = (1 - u) * (1 - v) * c[0][2] + u * (1 - v) * c[1][2] + u * v * c[2][2] + (1 - u) * v * c[3][2];
          project(px, py, pz, sx[p], sy[p]);
        }
        uint16_t col = texColor(F.type, i, j);
        cv.fillTriangle(sx[0], sy[0], sx[1], sy[1], sx[2], sy[2], col);
        cv.fillTriangle(sx[0], sy[0], sx[2], sy[2], sx[3], sy[3], col);
      }
    }
  }

  tft.drawRGBBitmap(0, 0, cv.getBuffer(), 240, 240);
  ay += SPIN;
  if (ay > 2 * M_PI) ay -= 2 * M_PI;
}
