#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <bcrypt.h>
#include <algorithm>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cwchar>
#include <cstdarg>
#include "polish_curve.h"

namespace {
// LMB 0.9.1 Moonshot, locally converted title 1.0.2.1.
// The runtime owns the PLAYER_PED_ID entry and supplies its continuation.
struct ScriptCall { uint64_t* input; uint64_t* output; int count; int capacity; };
using Handler = void (WINAPI*)(ScriptCall*);
using Register = Handler (WINAPI*)(Handler);
struct alignas(16) Cells { uint64_t value[8]{}; };
struct Profile { uint32_t key; float scale; };
constexpr uintptr_t entityExists = 0x03c07510;
constexpr uintptr_t playerVehicle = 0x04bf5050;
constexpr uintptr_t entitySpeed = 0x03c0a900;
constexpr uintptr_t setRadarConfig = 0x044c3b40;
constexpr uintptr_t setZoomProfile = 0x044c3b90;
constexpr uint32_t cityConfig = 0xeec15169, countryConfig = 0xe85aa1b0;
constexpr uint32_t cityProfile = 0x3589012a, countryProfile = 0x111bf7a4;
uintptr_t image;
Handler forwardPlayer;
std::atomic_flag inUpdate;
wchar_t logPath[MAX_PATH];

void report(const char* format, ...) {
    FILE* file = nullptr;
    if (_wfopen_s(&file, logPath, L"a") || !file) return;
    SYSTEMTIME time{};
    GetLocalTime(&time);
    fprintf(file, "%02u:%02u:%02u ", time.wHour, time.wMinute, time.wSecond);
    va_list args;
    va_start(args, format);
    vfprintf(file, format, args);
    va_end(args);
    fputc('\n', file);
    fclose(file);
}

bool matchesTitle(const wchar_t* path) {
    BYTE expected[] = {0x4c,0x84,0xb7,0x98,0xd3,0x80,0x06,0x0b,0xcd,0xb5,0x7e,0xf6,0xc9,0xa3,0x80,0xd4,
                       0x87,0x87,0x3b,0xca,0xd9,0x27,0xcf,0xad,0x85,0xde,0x20,0x69,0x43,0x54,0x80,0x79};
    FILE* f = nullptr;
    if (_wfopen_s(&f, path, L"rb") || !f) return false;
    BCRYPT_HASH_HANDLE hash{};
    bool ok = BCryptCreateHash(BCRYPT_SHA256_ALG_HANDLE, &hash, nullptr, 0, nullptr, 0, 0) == 0;
    BYTE block[32768], actual[32];
    while (ok) {
        const auto n = fread(block, 1, sizeof(block), f);
        if (!n) break;
        ok = BCryptHashData(hash, block, static_cast<ULONG>(n), 0) == 0;
    }
    ok = ok && !ferror(f) && BCryptFinishHash(hash, actual, sizeof(actual), 0) == 0 &&
         memcmp(expected, actual, sizeof(expected)) == 0;
    if (hash) BCryptDestroyHash(hash);
    fclose(f);
    return ok;
}

Cells call(uintptr_t address, Cells args, int count) {
    Cells result;
    ScriptCall ctx{args.value, result.value, count, 4};
    reinterpret_cast<Handler>(image + address)(&ctx);
    return result;
}

float* radarScale() {
    const auto radar = *reinterpret_cast<uintptr_t*>(image + 0x074fc260);
    if (!radar || radar % 8) return nullptr;
    const auto profiles = *reinterpret_cast<const Profile**>(radar + 0x60);
    const auto count = *reinterpret_cast<const uint16_t*>(radar + 0x68);
    if (!profiles || count < 3 || count > 64) return nullptr;
    bool city = false, country = false, third = false;
    for (unsigned i = 0; i < count; ++i) {
        const auto entry = profiles[i];
        if (entry.key == cityProfile && entry.scale == 0.60f) city = true;
        if (entry.key == countryProfile && entry.scale == 0.30f) country = true;
        if (entry.key == 0x2beceb22 && entry.scale == 0.01f) third = true;
    }
    return city && country && third ? reinterpret_cast<float*>(radar + 0x4a0) : nullptr;
}

static_assert(polish::useCountry(60, false) && !polish::useCountry(59, false));
static_assert(polish::useCountry(58, true) && !polish::useCountry(57.9f, true));

void tick(const ScriptCall* ctx) {
    static ULONGLONG last = 0;
    const auto now = GetTickCount64();
    if (now - last < 16 || !ctx || ctx->count < 0 || !ctx->output) return;
    const float dt = std::min(0.1f, static_cast<float>(now-last) / 1000.f);
    last = now;
    Cells player{{ctx->output[0], ctx->output[1]}};
    if (!(player.value[0] || player.value[1]) || !(call(entityExists, player, 2).value[0] & 0xff)) return;
    auto scale = radarScale();
    if (!scale) return;
    const float prior = *static_cast<volatile float*>(scale);
    if (!(prior >= 0.0099f && prior <= 1.051f)) return;
    Cells car = call(playerVehicle, player, 3);
    const bool driving = car.value[0] || car.value[1];
    float mph = 0;
    if (driving) {
        if (!(call(entityExists, car, 2).value[0] & 0xff)) return;
        mph = std::bit_cast<float>(static_cast<uint32_t>(call(entitySpeed, car, 2).value[0])) * 2.2369363f;
        if (!(mph >= 0 && std::isfinite(mph))) return;
    }
    
    const float target = polish::zoom(mph);
    constexpr bool passive = false;
    static bool country = false;
    if (!passive) {
        const bool nextCountry = polish::useCountry(mph, country);
        if (nextCountry != country) {
            const uint32_t config = nextCountry ? countryConfig : cityConfig;
            const uint32_t profile = nextCountry ? countryProfile : cityProfile;
            call(setRadarConfig, Cells{{config}}, 1);
            call(setZoomProfile, Cells{{profile}}, 1);
            country = nextCountry;
            // Refresh after a native profile switch before touching its scale.
            scale = radarScale();
            if (!scale) return;
        }
        const float response = polish::response(mph);
        float next = target + (prior-target) * std::exp(-response * dt);
        if (std::abs(next-target) < 0.0005f) next = target;
        if (*static_cast<volatile float*>(scale) != next) *static_cast<volatile float*>(scale) = next;
    }

}

void WINAPI playerUpdate(ScriptCall* ctx) {
    forwardPlayer(ctx);
    if (inUpdate.test_and_set(std::memory_order_acquire)) return;
    static bool fault = false;
    if (!fault) {
        __try { tick(ctx); }
        __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
            fault = true;
            report("Stopped minimap updates after invalid title state.");
        }
    }
    inUpdate.clear(std::memory_order_release);
}

DWORD WINAPI start(void* module) {
    wchar_t path[MAX_PATH]{};
    auto length = GetModuleFileNameW(static_cast<HMODULE>(module), path, MAX_PATH);
    if (!length || length >= MAX_PATH) return 0;
    auto slash = wcsrchr(path, L'\\');
    if (!slash) return 0;
    slash[1] = 0;
    if (swprintf_s(logPath, L"%shawkeye_lmb_rc1.log", path) < 0) return 0;
    length = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (!length || length >= MAX_PATH || !matchesTitle(path)) { report("Unsupported title executable."); return 0; }
    image = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    const auto runtime = GetModuleHandleW(L"larp_runtime.dll");
    const auto symbol = runtime ? GetProcAddress(runtime, "nvi_register_ped_hook_v1") : nullptr;
    if (!symbol) { report("Missing LMB player callback."); return 0; }
    auto bind = std::bit_cast<Register>(symbol);
    // The runtime exposes one slot. Resolve the continuation before publishing our callback.
    for (int attempt=0; attempt < 120 && !forwardPlayer; ++attempt) {
        forwardPlayer = bind(nullptr);
        if (!forwardPlayer) Sleep(250);
    }
    if (!forwardPlayer) { report("LMB player continuation unavailable."); return 0; }

    bind(playerUpdate);
    report("Hawkeye 0.11.0 RC1: LMB callback registered; embedded curve 5 mph / 1.35 / +/-10 mph; CITY 40%, COUNTRY 70%.");
    return 0;
}
}

BOOL WINAPI DllMain(HINSTANCE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        HANDLE thread = CreateThread(nullptr, 0, start, module, 0, nullptr);
        if (!thread) return FALSE;
        CloseHandle(thread);
    }
    return TRUE;
}
