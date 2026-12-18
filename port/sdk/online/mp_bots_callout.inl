// port/sdk/online/mp_bots_callout.inl: callouts from the player at this machine to the bots on their side.
// (Part of mp_bots.cpp, which includes this file. It is not compiled on its own.)
//
// Start Menu > Settings > Network > Bot Callouts ([network] bot_callouts: port_config_bot_callouts; off by default,
// as Halo 3 has no callouts). With it on, the Callout binding (Keyboard & Mouse, T by default) or a quick tap of a
// controller's D-pad Up (port_input_take_callout_press) tags what the player is aiming at:
//   - an enemy near the crosshair and in plain view of them: the nearest one or two free bots of the side go after him,
//     a side of him each when there are two (plan_choose_lane), and the whole side knows where he is
//     (plan_note_sighting, as if a teammate had called him out);
//   - otherwise the spot the crosshair rests on: the nearest free bot goes to somewhere that overlooks it, and stays
//     there watching it while the callout lasts.
// A toast (GUIDE_TOAST_CALLOUT) says what was called and who answered.
//
// Only the machine hosting the match runs the bots, so only its player's callouts reach them. A callout changes what
// bots mean to do (their plans, where they stand and look), never the game itself: they still play through a
// player's inputs, so films and network play are as before.

extern "C" {
PORT_MS_ABI int port_config_bot_callouts(void);
PORT_MS_ABI int port_input_take_callout_press(void);
}
#define BOT_CALLOUT_TOAST_KIND GUIDE_TOAST_CALLOUT

// (_callout_none, _callout_enemy, _callout_area: mp_bots_plan.inl)
#define BOT_CALLOUT_RESPONDERS 2
#define BOT_CALLOUT_ENEMY_TICKS 300 // ten seconds
#define BOT_CALLOUT_AREA_TICKS 600  // twenty

struct s_bot_callout {
    int kind;
    int enemy;           // _callout_enemy: who (absolute player index)
    int side;            // the side that made it
    real_point3d pos;    // where: the enemy as last seen by the one who called him, or the spot
    long tick;           // when it was made
    long until;          // in force until
    int responders[BOT_CALLOUT_RESPONDERS]; // the bots answering it (-1 none)
};
static s_bot_callout g_callout = { _callout_none, -1, -1, { 0.0f, 0.0f, 0.0f }, 0, 0, { -1, -1 } };

static void bot_callout_end(void)
{
    g_callout.kind = _callout_none;
    g_callout.enemy = -1;
    for (int i = 0; i < BOT_CALLOUT_RESPONDERS; i++)
        g_callout.responders[i] = -1;
}

// The callout bot `abs` is answering, if any: what kind, the enemy, and where.
static bool bot_callout_job(int abs, long now_tick, int *kind, int *enemy, real_point3d *pos)
{
    if (g_callout.kind == _callout_none || now_tick < g_callout.tick || now_tick >= g_callout.until)
        return false;
    for (int i = 0; i < BOT_CALLOUT_RESPONDERS; i++) {
        if (g_callout.responders[i] == abs) {
            *kind = g_callout.kind;
            *enemy = g_callout.enemy;
            *pos = g_callout.pos;
            return true;
        }
    }
    return false;
}

// A gamertag as plain text for the toast (what is not ASCII shows as '?').
static void bot_callout_name(int abs, char out[16])
{
    out[0] = 0;
    s_data_array *players = tls_player_data();
    if (!players || !players->data || abs < 0 || abs >= 16)
        return;
    const player_datum *pl = (const player_datum *)datum_try_and_get_absolute(players, abs);
    if (!pl)
        return;
    int n = 0;
    for (; n < 15 && pl->configuration.host.name[n] != 0; n++) {
        unsigned int ch = (unsigned int)pl->configuration.host.name[n];
        out[n] = (ch >= 32 && ch < 127) ? (char)ch : '?';
    }
    out[n] = 0;
}

// The player at this machine, alive and in a match: their absolute index, eye and aim. False otherwise.
static bool bot_callout_caller(int *out_abs, real_point3d *eye, real_vector3d *aim)
{
    if (!player_mapping_globals || game_is_ui_shell() || tls_game_globals()->options.game_playback != 0 ||
        !game_engine_running() || !game_engine_in_round())
    {
        return false;
    }
    long handle = NONE;
    for (int u = 0; u < 4 && handle == NONE; u++)
        handle = player_mapping_globals->player_indices[u];
    int abs = (int)(handle & 0xFFFF);
    if (handle == NONE || abs < 0 || abs >= 16 || !g_obj_players[abs].present || !plan_player_alive(abs))
        return false;
    const unit_datum *unit = (const unit_datum *)object_try_and_get_unsafe_and_verify_type(
        g_obj_players[abs].unit, _object_mask_unit);
    if (!unit)
        return false;
    real_vector3d a = unit->unit.aiming_vector;
    float len = sqrtf(a.i * a.i + a.j * a.j + a.k * a.k);
    if (len < 0.001f)
        return false;
    a.i /= len;
    a.j /= len;
    a.k /= len;
    const real_point3d &p = g_obj_players[abs].pos;
    real_point3d e = { p.x, p.y, p.z + 0.62f - 0.25f * clampf(unit->unit.crouch_amount, 0.0f, 1.0f) };
    *out_abs = abs;
    *eye = e;
    *aim = a;
    return true;
}

// The enemy the crosshair is on or near, in plain view from `eye` (-1 none): the one nearest the line of the aim, for
// how far off he is (about a body's width of slack, more for someone close).
static int bot_callout_pick_enemy(int side, const real_point3d &eye, const real_vector3d &aim)
{
    int best = -1;
    float best_off = 1e30f;
    for (int p = 0; p < 16; p++) {
        const s_obj_player &o = g_obj_players[p];
        if (!o.present || !o.alive || o.side == side || !plan_player_alive(p))
            continue;
        real_vector3d to = { o.pos.x - eye.x, o.pos.y - eye.y, o.pos.z + 0.45f - eye.z };
        float d = sqrtf(to.i * to.i + to.j * to.j + to.k * to.k);
        if (d < 0.5f || d > 120.0f)
            continue;
        float along = (to.i * aim.i + to.j * aim.j + to.k * aim.k) / d;
        if (along <= 0.0f)
            continue;
        float angle = acosf(clampf(along, -1.0f, 1.0f));
        float slack = clampf(1.2f / d, 0.06f, 0.22f);
        if (angle > slack)
            continue;
        real_vector3d short_of = { to.i * 0.96f, to.j * 0.96f, to.k * 0.96f };
        if (bot_ray_static(eye, short_of, 0))
            continue; // (a wall in between)
        float off = angle / slack;
        if (off < best_off) {
            best_off = off;
            best = p;
        }
    }
    return best;
}

// Picks who answers: the side's bots, nearest first, those fighting now only if nobody else is free.
static int bot_callout_pick_responders(int side, const real_point3d &pos, int want, int out[BOT_CALLOUT_RESPONDERS])
{
    float score[16];
    int cand[16];
    int n = 0;
    for (int b = 0; b < 16; b++) {
        const s_obj_player &o = g_obj_players[b];
        if (!o.present || !o.alive || !o.bot || o.side != side || !g_brains[b].alive)
            continue;
        float s = vec_dist(o.pos, pos);
        if (g_brains[b].target_player_index != NONE)
            s += 40.0f; // (busy in a fight of its own)
        cand[n] = b;
        score[n] = s;
        n++;
    }
    int got = 0;
    for (; got < want && got < BOT_CALLOUT_RESPONDERS; got++) {
        int best = -1;
        for (int i = 0; i < n; i++)
            if (cand[i] >= 0 && (best < 0 || score[i] < score[best]))
                best = i;
        if (best < 0)
            break;
        out[got] = cand[best];
        cand[best] = -1;
    }
    for (int i = got; i < BOT_CALLOUT_RESPONDERS; i++)
        out[i] = -1;
    return got;
}

// Once a tick from bots_shared_tick: ends a callout that is over, keeps one going, and takes a new press.
static void bot_callout_tick(long now_tick)
{
    if (now_tick < g_callout.tick) // (a new map or round: the clock went back)
        bot_callout_end();
    if (g_callout.kind != _callout_none && now_tick >= g_callout.until)
        bot_callout_end();
    if (g_callout.kind == _callout_enemy && !plan_player_alive(g_callout.enemy))
        bot_callout_end();

    // Keeping it going: the enemy where the caller can still see him (they would keep calling it), and a bot watching
    // a spot it was sent to watch staying there while the callout lasts.
    if (g_callout.kind != _callout_none) {
        int caller = -1;
        real_point3d eye;
        real_vector3d aim;
        if (g_callout.kind == _callout_enemy && bot_callout_caller(&caller, &eye, &aim) &&
            g_obj_players[caller].side == g_callout.side)
        {
            const real_point3d &ep = g_obj_players[g_callout.enemy].pos;
            real_vector3d to = { (ep.x - eye.x) * 0.96f, (ep.y - eye.y) * 0.96f, (ep.z + 0.45f - eye.z) * 0.96f };
            if (vec_dist(ep, eye) < 120.0f && !bot_ray_static(eye, to, 0)) {
                g_callout.pos = ep;
                plan_note_sighting(g_callout.side, g_callout.enemy, ep, now_tick, false);
            }
        }
        if (g_callout.kind == _callout_area) {
            for (int i = 0; i < BOT_CALLOUT_RESPONDERS; i++) {
                int b = g_callout.responders[i];
                if (b < 0)
                    continue;
                s_bot_brain &br = g_brains[b];
                if (br.hold_node >= 0 && br.hold_node < g_nav.count && now_tick < br.hold_until_tick &&
                    vec_dist(g_nav.nodes[br.hold_node].pos, g_callout.pos) < 18.0f && br.hold_until_tick < g_callout.until)
                {
                    br.hold_until_tick = g_callout.until;
                }
            }
        }
    }

    // A new press. (Taken whether or not callouts are on, so one made with them off does nothing later.)
    if (!port_input_take_callout_press() || !port_config_bot_callouts())
        return;
    int caller = -1;
    real_point3d eye;
    real_vector3d aim;
    if (!bot_callout_caller(&caller, &eye, &aim))
        return;
    // (No bots in the match: nobody to call to, and nothing to say. D-pad Up is the Forge monitor's too.)
    bool any_bots = false;
    for (int b = 0; b < 16 && !any_bots; b++)
        any_bots = g_obj_players[b].present && g_obj_players[b].bot;
    if (!any_bots)
        return;
    const int side = g_obj_players[caller].side;
    if (!game_engine_has_teams() || plan_side_slot(side) < 0) {
        guide_toast_post(BOT_CALLOUT_TOAST_KIND, "Callout", "Callouts are for team games", "", "");
        return;
    }

    int kind = _callout_none;
    int enemy = bot_callout_pick_enemy(side, eye, aim);
    real_point3d pos = eye;
    if (enemy >= 0) {
        kind = _callout_enemy;
        pos = g_obj_players[enemy].pos;
    } else {
        real_vector3d reach = { aim.i * 90.0f, aim.j * 90.0f, aim.k * 90.0f };
        float t = 1.0f;
        if (bot_ray_static(eye, reach, &t)) {
            t = t > 0.02f ? t - 0.01f : 0.0f;
            pos.x = eye.x + reach.i * t;
            pos.y = eye.y + reach.j * t;
            pos.z = eye.z + reach.k * t;
            kind = _callout_area;
        }
    }
    if (kind == _callout_none) {
        guide_toast_post(BOT_CALLOUT_TOAST_KIND, "Callout", "Nothing there to call out", "", "");
        return;
    }

    int responders[BOT_CALLOUT_RESPONDERS];
    int got = bot_callout_pick_responders(side, pos, kind == _callout_enemy ? 2 : 1, responders);
    g_callout.kind = kind;
    g_callout.enemy = enemy;
    g_callout.side = side;
    g_callout.pos = pos;
    g_callout.tick = now_tick;
    g_callout.until = now_tick + (kind == _callout_enemy ? BOT_CALLOUT_ENEMY_TICKS : BOT_CALLOUT_AREA_TICKS);
    for (int i = 0; i < BOT_CALLOUT_RESPONDERS; i++)
        g_callout.responders[i] = responders[i];
    if (kind == _callout_enemy)
        plan_note_sighting(side, enemy, pos, now_tick, false);
    // The ones answering think again now, not at their next turn to.
    for (int i = 0; i < got; i++) {
        s_bot_brain &br = g_brains[responders[i]];
        br.plan_think_tick = now_tick;
        br.plan_review_tick = now_tick;
        br.hold_until_tick = 0;
        br.hold_on_arrival = false;
        tele_event(now_tick, responders[i], "callout", kind, enemy);
    }

    char who[16], first[16], second[16], text[64], hint[64];
    first[0] = second[0] = 0;
    if (got >= 1)
        bot_callout_name(responders[0], first);
    if (got >= 2)
        bot_callout_name(responders[1], second);
    if (kind == _callout_enemy) {
        bot_callout_name(enemy, who);
        csnzprintf(text, sizeof(text), "Enemy: %s", who[0] ? who : "spotted");
    } else {
        csnzprintf(text, sizeof(text), "Watch this spot");
    }
    if (got == 0)
        csnzprintf(hint, sizeof(hint), "No teammate bots to send");
    else if (got == 1)
        csnzprintf(hint, sizeof(hint), "%s is on it", first);
    else
        csnzprintf(hint, sizeof(hint), "%s and %s are on it", first, second);
    guide_toast_post(BOT_CALLOUT_TOAST_KIND, "Callout", text, "", hint);
}
