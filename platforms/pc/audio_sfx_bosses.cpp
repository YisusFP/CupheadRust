// One-shots del jugador y de los jefes de tierra (Veggies, Devil) por bits de sfx_flags.
#include "audio_internal.h"

// Jugador y The Root Pack: volumenes exactos (AudioSource.m_Volume * bus del AudioMixer).
void play_ground_sfx(AudioEngine &audio, const SoundBank &bank, const GameState &state, uint32_t flags)
{
    // Volumenes exactos: AudioSource.m_Volume * bus del AudioMixer (Announcer=-7dB, creatures=-3.5dB)
    if (flags & SFX_JUMP)
        play_variant(audio, bank.sfx_jump, 3, 0.50f);
    if (flags & SFX_DASH)
        play_variant(audio, bank.sfx_dash, 3, 0.80f);
    if (flags & SFX_PARRY)
        play_variant(audio, bank.sfx_parry, 2, 1.00f);
    if (flags & SFX_HIT)
        play_variant(audio, bank.sfx_hit, 5, 0.60f);
    if (flags & SFX_POTATO_SPIT)
        play_variant(audio, bank.sfx_potato_spit, 3, 0.50f);   // 0.75 * creatures(-3.5dB)
    if (flags & SFX_CARROT_BEAM)
        play_variant(audio, bank.sfx_carrot_beam, 2, 0.22f);   // 0.30 * creatures
    if (flags & SFX_KNOCKOUT)
        play_clip(audio, bank.sfx_knockout, 0.90f);            // sfx_level_announcer_knockout_bell
    if (flags & SFX_EX_FIRE)
        play_variant(audio, bank.sfx_ex_fire, 4, 1.00f);       // sfx_player_ex_forward_ground
    if (flags & SFX_EX_HIT)
        play_variant(audio, bank.sfx_ex_hit, 3, 0.60f);        // sfx_player_ex_impact
    if (flags & SFX_PARRY_FULL)
        play_clip(audio, bank.sfx_parry_full, 1.00f);
    if (flags & SFX_LAND)
        play_variant(audio, bank.sfx_land, 2, 0.25f);          // sfx_player_land_ground
    if (flags & SFX_PARRY_POWER)
        play_variant(audio, bank.sfx_parry_power, 2, 0.90f);
    if ((flags & SFX_DAMAGE_CRACK) && state.hp >= 1)
    {
        static const float CRACK_VOL[4] = {0.70f, 0.75f, 0.80f, 0.82f};
        int level = (state.hp >= 4) ? 1 : (state.hp == 3) ? 2 : (state.hp == 2) ? 3 : 4;
        play_clip(audio, bank.sfx_damage_crack[level - 1], CRACK_VOL[level - 1]);
    }
    if (flags & SFX_POTATO_GROUND)
        play_clip(audio, bank.sfx_potato_ground, 0.50f);       // 0.70 * creatures
    if (flags & SFX_POTATO_WORM)
        play_variant(audio, bank.sfx_potato_worm, 2, 0.55f);   // 0.80 * creatures
    if (flags & SFX_ONION_RISE)
        play_clip(audio, bank.sfx_onion_rise, 0.55f);          // 0.80 * creatures
    if (flags & SFX_ONION_CRY)
        play_clip(audio, bank.sfx_onion_crying, 0.45f);        // 0.65 * creatures
    if (flags & SFX_ONION_DROP)
    {
        // scene_level_veggies.unity: cada gota tiene pitch propio (001..006) y suena por cada impacto
        static const float DROP_PITCH[6] = {1.03f, 1.00f, 0.96f, 1.02f, 0.98f, 1.00f};
        int drops = (state.veggies.onion_drops > 0) ? (int)state.veggies.onion_drops : 1;
        for (int d = 0; d < drops; d++)
            play_variant_pitched(audio, bank.sfx_onion_teardrop, DROP_PITCH, 6, 0.32f);
    }
    if (flags & SFX_ONION_DIE)
        play_clip(audio, bank.sfx_onion_die, 0.50f);           // 0.70 * creatures
    if (flags & SFX_ONION_BASHFUL)
        play_clip(audio, bank.sfx_onion_bashful, 0.50f);
    if (flags & SFX_RADISH_START)
        play_clip(audio, bank.sfx_radish_start, 0.58f);
    if (flags & SFX_RADISH_DIE)
        play_clip(audio, bank.sfx_radish_death, 0.70f);
    if (flags & SFX_CARROT_RISE)
        play_clip(audio, bank.sfx_carrot_rise, 0.52f);
    if (flags & SFX_CARROT_MIND)
        play_clip(audio, bank.sfx_carrot_mindmeld, 0.42f);
    if (flags & SFX_CARROT_DIE)
        play_clip(audio, bank.sfx_carrot_die, 0.70f);
    if (flags & SFX_BOSS_EXPLO)
        play_clip(audio, bank.sfx_boss_explo, 0.80f);
    if (flags & SFX_WORM_EXPLODE)
        play_variant(audio, bank.sfx_worm_explode, 2, 0.68f);
    if (flags & SFX_CARROT_BOMB)
        play_variant(audio, bank.sfx_carrot_bomb, 4, 0.68f);
    if (flags & SFX_RADISH_END)
        play_clip(audio, bank.sfx_radish_end, 0.60f);
    if (flags & SFX_RADISH_VOICE_DIE)
        play_clip(audio, bank.sfx_radish_voice_death, 0.60f);
    if (flags & SFX_PLAYER_DEATH)
        play_variant(audio, bank.sfx_player_death, 2, 1.00f);
}

// The Devil: fases 1-2 (dflags) y fase 3 (p3flags).
void play_devil_sfx(AudioEngine &audio, const SoundBank &bank, const GameState &state, uint32_t dflags,
                    uint32_t p3flags)
{
    if (dflags & DEVIL_SFX_INTRO_PUPILS)
        play_clip(audio, bank.sfx_devil_intro_pupils, 0.65f);
    if (dflags & DEVIL_SFX_RAM_START)
        play_clip(audio, bank.sfx_devil_ram_start, 0.70f);
    if (dflags & DEVIL_SFX_RAM_CLAP)
    {
        play_variant(audio, bank.sfx_devil_ram_clap, 2, 0.85f);
        play_clip(audio, bank.sfx_devil_ram_slap, 0.75f);
    }
    if (dflags & DEVIL_SFX_RAM_END)
        play_clip(audio, bank.sfx_devil_ram_end, 0.65f);
    if (dflags & DEVIL_SFX_SPIDER_INTRO)
        play_clip(audio, bank.sfx_devil_spider_intro, 0.72f);
    if (dflags & DEVIL_SFX_SPIDER_FALL)
        play_variant(audio, bank.sfx_devil_spider_fall, 2, 0.65f);
    if (dflags & DEVIL_SFX_SPIDER_HIT)
        play_variant(audio, bank.sfx_devil_spider_hit, 2, 0.80f);
    if (dflags & DEVIL_SFX_SPIDER_END)
        play_clip(audio, bank.sfx_devil_spider_end, 0.68f);
    if (dflags & DEVIL_SFX_DRAGON_START)
        play_clip(audio, bank.sfx_devil_dragon_start, 0.78f);
    if (dflags & DEVIL_SFX_DRAGON_END)
        play_clip(audio, bank.sfx_devil_dragon_end, 0.68f);
    if (dflags & DEVIL_SFX_TRIDENT_START)
        play_clip(audio, bank.sfx_devil_trident_start, 0.72f);
    if (dflags & DEVIL_SFX_TRIDENT_HEAD)
        play_clip(audio, bank.sfx_devil_trident_head, 0.65f);
    if (dflags & DEVIL_SFX_TRIDENT_ATK)
        play_variant(audio, bank.sfx_devil_trident_atk, 2, 0.75f);
    if (dflags & DEVIL_SFX_TRIDENT_END)
        play_clip(audio, bank.sfx_devil_trident_end, 0.68f);
    if (dflags & DEVIL_SFX_PROJ_START)
        play_clip(audio, bank.sfx_devil_proj_start, 0.65f);
    if (dflags & DEVIL_SFX_PROJ_STOP)
        play_clip(audio, bank.sfx_devil_proj_stop, 0.58f);
    if (dflags & DEVIL_SFX_BOUNCE)
        play_variant(audio, bank.sfx_devil_bounce, 2, 0.55f);
    if (dflags & DEVIL_SFX_RING)
        play_variant(audio, bank.sfx_devil_ring, 2, 0.62f);
    if (dflags & DEVIL_SFX_IMP_SPAWN)
        play_variant(audio, bank.sfx_devil_imp_spawn, 2, 0.62f);
    if (dflags & DEVIL_SFX_IMP_DEATH)
        play_variant(audio, bank.sfx_devil_imp_death, 2, 0.72f);
    if (dflags & DEVIL_SFX_P1_DEATH)
        play_clip(audio, bank.sfx_devil_p1_death, 0.85f);
    if (dflags & DEVIL_SFX_IMP_STEP)
        play_variant(audio, bank.sfx_devil_imp_step, 2, 0.34f);
    if (dflags & DEVIL_SFX_TRANS_STING)
        play_clip(audio, bank.sfx_devil_trans_sting, 0.72f);
    if (dflags & DEVIL_SFX_PLAYER_SCARED)
        play_clip(audio, bank.sfx_player_intro_scared, 0.8f);
    if (p3flags & DEVIL_P3_SFX_INTRO_END)
        play_clip(audio, bank.sfx_devil_p3_intro_end, 0.78f);
    if (p3flags & DEVIL_P3_SFX_BOMB_APPEAR)
        play_clip(audio, bank.sfx_devil_p3_bomb_appear, 0.68f);
    if (p3flags & DEVIL_P3_SFX_BOMB_ATK)
        play_clip(audio, bank.sfx_devil_p3_bomb_atk, 0.75f);
    if (p3flags & DEVIL_P3_SFX_BOMB_EXPLO)
        play_variant(audio, bank.sfx_devil_p3_bomb_explo, 2, 0.85f);
    if (p3flags & DEVIL_P3_SFX_SPIRAL_ATK)
        play_clip(audio, bank.sfx_devil_p3_spiral_atk, 0.75f);
    if (p3flags & DEVIL_P3_SFX_HURT_TRANS)
        play_variant(audio, bank.sfx_devil_p3_hurt_trans, 2, 0.82f);
    if (p3flags & DEVIL_P3_SFX_HAND_REL)
        play_clip(audio, bank.sfx_devil_p3_hand_rel, 0.72f);
    if (p3flags & DEVIL_P3_SFX_FAT_SPAWN)
        play_variant(audio, bank.sfx_devil_p3_fat_spawn, 2, 0.65f);
    if (p3flags & DEVIL_P3_SFX_FAT_ATK)
        play_variant(audio, bank.sfx_devil_p3_fat_atk, 2, 0.70f);
    if (p3flags & DEVIL_P3_SFX_FAT_DIE)
        play_variant(audio, bank.sfx_devil_p3_fat_die, 2, 0.76f);
    if (p3flags & DEVIL_P3_SFX_SWOOP_ATK)
        play_variant(audio, bank.sfx_devil_p3_swoop_atk, 2, 0.65f);
    if (p3flags & DEVIL_P3_SFX_SWOOP_DIE)
        play_variant(audio, bank.sfx_devil_p3_swoop_die, 2, 0.68f);
    if (p3flags & DEVIL_P3_SFX_SWOOP_END)
        play_variant(audio, bank.sfx_devil_p3_swoop_end, 2, 0.58f);
    if (p3flags & DEVIL_P3_SFX_CRY)
        play_variant(audio, bank.sfx_devil_p3_cry, 2, 0.75f);
}

