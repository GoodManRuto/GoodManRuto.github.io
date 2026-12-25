// Particle engine for the name header, compiled to WebAssembly.
// clang++ --target=wasm32 -O3 -nostdlib -fno-exceptions -Wl,--no-entry -Wl,--export-dynamic -o particles.wasm src/particles.cpp
#define EXPORT extern "C" __attribute__((visibility("default")))

struct Particle { float x, y, vx, vy, tx, ty; };

static const int MAX = 2600;
static Particle p[MAX];
static float out[MAX * 2];
static int count = 0;
static unsigned seed = 2463534242u;

static float rnd() {
    seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5;
    return (seed & 0xFFFFFF) / 16777216.0f;
}

EXPORT void reset() { count = 0; }

EXPORT void add(float tx, float ty, float w, float h) {
    if (count >= MAX) return;
    p[count++] = { rnd() * w, rnd() * h, 0, 0, tx, ty };
}

EXPORT void burst() {
    for (int i = 0; i < count; i++) {
        p[i].vx += (rnd() - 0.5f) * 22.0f;
        p[i].vy += (rnd() - 0.5f) * 22.0f;
    }
}

// Spring every particle toward its target, with a little jitter.
EXPORT float* step() {
    for (int i = 0; i < count; i++) {
        Particle& q = p[i];
        q.vx = (q.vx + (q.tx - q.x) * 0.018f) * 0.86f + (rnd() - 0.5f) * 0.12f;
        q.vy = (q.vy + (q.ty - q.y) * 0.018f) * 0.86f + (rnd() - 0.5f) * 0.12f;
        q.x += q.vx;
        q.y += q.vy;
        out[i * 2] = q.x;
        out[i * 2 + 1] = q.y;
    }
    return out;
}

EXPORT int size() { return count; }
