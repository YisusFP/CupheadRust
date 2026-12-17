#include <SDL.h>
#include "app.h"
#include <jni.h>
#include <algorithm>
#include <cstdio>
#include <cmath>
#include <atomic>
#include <mutex>
#include <time.h>
#include <unistd.h>

namespace {
constexpr int capacity = 120;
std::atomic<bool> enabled{false};
std::mutex guard;
std::atomic<int> currentScene{0};
std::atomic<bool> requestedSync{false};
struct Stats {
    long long sumFrame, maxFrame;
    int intervals, over25, over50, over100, scene;
    bool mixed;
    int forestPeak = -1, flowers = 0, spikers = 0;
    float peakX = 0;
    long long last, start, cpuStart, sumPresent, slow, worst;
    int frames, next, count;
    float history[capacity];
};
Stats stats{};

long long micros(clockid_t id) {
    timespec t{};
    clock_gettime(id, &t);
    return t.tv_sec * 1000000LL + t.tv_nsec / 1000;
}

float residentMiB() {
    long pages = 0;
    FILE* file = std::fopen("/proc/self/statm", "r");
    if (!file) return -1;
    const int ok = std::fscanf(file, "%*s %ld", &pages);
    std::fclose(file);
    return ok == 1 ? pages * float(getpagesize()) / 1048576.f : -1;
}
}

void perf_scene(const App& app) {
    int scene = app.mode;
    if (app.trans.phase != SceneTrans::NONE) scene = 18;
    else if (app.paused) scene = 19;
    else if (app.end.mode != END_NONE) scene = 20;
    currentScene.store(scene, std::memory_order_relaxed);
    requestedSync.store(app.menu_state.vsync, std::memory_order_relaxed);
    // Sample the non-interpolated state at most ten times per second.
    if (scene != MODE_FOREST || !enabled) return;
    static Uint32 nextSample = 0;
    const Uint32 now = SDL_GetTicks();
    if (nextSample && !SDL_TICKS_PASSED(now, nextSample)) return;
    nextSample = now + 100;
    ForestView camera{};
    ForestEnemyView enemies{};
    if (!forest_view(&app.state,&camera) || !forest_enemy_view(&app.state,&enemies)) return;
    int n=0, flowers=0, spikers=0;
    for (unsigned i=0;i<enemies.count && i<FOREST_EN_MAX;i++) {
        const auto& e = enemies.items[i];
        if (e.kind > FOREST_EK_ACORN && e.kind != FOREST_EK_SPIKER) continue;
        if (e.hp == 0 || std::abs(e.cx-camera.cam_x-app.state.shake_x)*0.811f >= 640 ||
            std::abs(e.cy-camera.cam_y-app.state.shake_y)*0.811f >= 360) continue;
        ++n;
        flowers += e.kind == FOREST_EK_GRUNT;
        spikers += e.kind == FOREST_EK_SPIKER;
    }
    std::lock_guard<std::mutex> lock(guard);
    if (n > stats.forestPeak) {
        stats.forestPeak=n;
        stats.peakX=app.state.x;
        stats.flowers=flowers;
        stats.spikers=spikers;
    }
}

// Intercept the Android executable's calls only, including loading screens.
extern "C" void __real_SDL_RenderPresent(SDL_Renderer*);
extern "C" void __wrap_SDL_RenderPresent(SDL_Renderer* renderer) {
    const bool measuring = enabled.load(std::memory_order_relaxed);
    const auto before = measuring ? micros(CLOCK_MONOTONIC) : 0;
    __real_SDL_RenderPresent(renderer);
    if (!measuring) return;
    const auto end = micros(CLOCK_MONOTONIC);
    std::lock_guard<std::mutex> lock(guard);
    if (!enabled || before < stats.start) return;
    int scene = currentScene.load(std::memory_order_relaxed);
    if (!stats.frames) stats.scene = scene;
    if (stats.scene != scene) stats.mixed = true;
    if (stats.last) {
        const auto dt = end - stats.last;
        stats.history[stats.next] = dt / 1000.f;
        stats.next = (stats.next + 1) % capacity;
        stats.count = std::min(capacity, stats.count + 1);
        stats.sumFrame += dt;
        ++stats.intervals;
        stats.maxFrame = std::max(stats.maxFrame, dt);
        stats.over25 += dt > 25000;
        stats.over50 += dt > 50000;
        stats.over100 += dt > 100000;
        stats.worst = std::max(stats.worst, dt);
        if (dt > 25000) ++stats.slow;
    }
    stats.last = end;
    ++stats.frames;
    stats.sumPresent += end - before;
}

extern "C" JNIEXPORT void JNICALL
Java_io_yisusfp_cupheadrust_PerfHud_reset(JNIEnv*, jclass, jboolean active) {
    std::lock_guard<std::mutex> lock(guard);
    stats = {};
    stats.start = micros(CLOCK_MONOTONIC);
    stats.cpuStart = micros(CLOCK_PROCESS_CPUTIME_ID);
    enabled.store(active, std::memory_order_release);
}

extern "C" JNIEXPORT void JNICALL
Java_io_yisusfp_cupheadrust_PerfHud_readStats(JNIEnv* env, jclass, jfloatArray dest) {
    float a[8 + capacity + 15]{};
    if (env->GetArrayLength(dest) < 8 + capacity + 15) return;
    {
        std::lock_guard<std::mutex> lock(guard);
        const auto end = micros(CLOCK_MONOTONIC);
        const auto cpu = micros(CLOCK_PROCESS_CPUTIME_ID);
        const auto elapsed = std::max(1LL, end - stats.start);
        a[0] = stats.frames * 1000000.f / elapsed;
        a[1] = stats.frames ? stats.sumPresent / (1000.f * stats.frames) : 0;
        a[2] = (cpu - stats.cpuStart) * 100.f / elapsed;
        a[3] = stats.worst / 1000.f;
        a[4] = float(stats.slow);
        a[5] = float(stats.count);
        for (int i = 0; i < stats.count; ++i) {
            a[8+i] = stats.history[(stats.next + capacity - stats.count + i) % capacity];
            a[6] += a[8+i];
        }
        if (stats.count) a[6] /= stats.count;
        a[128] = elapsed / 1000.f;
        a[129] = stats.frames;
        a[130] = stats.intervals ? stats.sumFrame / (1000.f * stats.intervals) : 0;
        a[131] = stats.maxFrame / 1000.f;
        a[132] = stats.over25;
        a[133] = stats.over50;
        a[134] = stats.over100;
        a[135] = stats.mixed ? 21 : currentScene.load(std::memory_order_relaxed);
        a[136] = stats.intervals;
        a[137] = stats.last ? std::max(0LL, end - stats.last) / 1000.f : -1;
        a[138] = requestedSync.load(std::memory_order_relaxed) ? 1.f : 0.f;
        a[139] = stats.forestPeak;
        a[140] = stats.peakX;
        a[141] = stats.flowers;
        a[142] = stats.spikers;
        stats.forestPeak = -1;
        stats.peakX = stats.flowers = stats.spikers = 0;
        stats.sumFrame = stats.maxFrame = stats.intervals = 0;
        stats.over25 = stats.over50 = stats.over100 = 0;
        stats.mixed = false;
        stats.frames = 0;
        stats.sumPresent = 0;
        stats.start = end;
        stats.cpuStart = cpu;
    }
    a[7] = residentMiB();
    env->SetFloatArrayRegion(dest, 0, 8 + capacity + 15, a);
}
