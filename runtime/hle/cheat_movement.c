// Vertical boosts use the same player collision and physics position as the room transitions.
#include "../game_addresses.h"
#include "../hle.h"
#include "../platform.h"
#include "../settings.h"
#include <math.h>
#include <string.h>

extern uint64_t doorjump_player(uint64_t frame);

static struct {
    uint64_t player, when;
    float floor, last, boost_time;
    unsigned still;
    bool grounded, spent, held;
} jump;

RT_ON_RESET(cheat_movement_reset) {
    memset(&jump, 0, sizeof jump);
}

void cheat_jump_tick(uint64_t frame, bool held, bool menu) {
    if (menu) {
        jump.player = 0;
        return;
    }

    uint64_t pc = doorjump_player(frame);
    if (!pc) { jump.player = 0; return; }
    float *pos = (float *)(uintptr_t)(pc + 0x80);
    float *copy = (float *)(uintptr_t)(pc + 0xb0);
    uint64_t component = LD64(pc + 0x150), body = component ? LD64(component + 0x10) : 0;
    double *physics = body ? (double *)(uintptr_t)(body + 0x1f8) : NULL;
    float y = pos[1];
    if (!physics || !isfinite(y) || fabs(physics[0] - pos[0]) > 0.1 || fabs(physics[2] - pos[2]) > 0.1) {
        jump.player = 0;
        return;
    }

    uint64_t now = plat_now_ns();
    if (pc != jump.player || now - jump.when > 160000000ull || fabsf(y - jump.last) > 3.0f) {
        memset(&jump, 0, sizeof jump);
        jump.player = pc;
        jump.when = now;
        jump.last = y;
        jump.held = held;
        return;
    }
    float dt = fminf((float)(now - jump.when) * 1e-9f, 0.05f);
    if (dt < 0.004f) return;  // The guest can poll its controller more than once per simulation step.
    jump.when = now;
    // Holding Moon Jump on entry still allows the floor to be detected.
    if (!(g_settings.cheat_moon_jump && held && jump.grounded) &&
        jump.boost_time <= 0 && fabsf(y - jump.last) < 0.012f) {
        if (jump.still < 5) ++jump.still;
        if (jump.still >= 5) {
            jump.floor = y;
            jump.grounded = true;
            jump.spent = false;
        }
    } else jump.still = 0;

    float lift = 0;
    if (jump.grounded && y >= jump.floor - 0.4f) {
        if (g_settings.cheat_moon_jump && held) {
            // Get the previous boost back if gravity already took part of it.
            lift = fmaxf(jump.last - y, 0) + 4.5f * dt;
        } else if (g_settings.cheat_double_jump) {
            if (held && !jump.held && !jump.spent && y > jump.floor + 0.16f) {
                jump.boost_time = 0.19f;
                jump.spent = true;
            }
            if (jump.boost_time > 0) {
                lift = fmaxf(jump.last - y, 0) + 9.0f * jump.boost_time / 0.19f * dt;
                jump.boost_time -= dt;
            }
        }
    }
    lift = fmaxf(0, fminf(lift, jump.floor + 5.5f - y));
    if (lift > 0 && isfinite(physics[1])) {
        pos[1] = copy[1] = y + lift;
        physics[1] += lift;
    }
    jump.last = y + lift;
    jump.held = held;
}
