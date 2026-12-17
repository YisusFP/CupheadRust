//! Sonidos de los enemigos que salen de un cambio de estado dentro del cuadro o de eventos de animacion
//! (AudioManager.Play/PlayLoop/Stop de los scripts C#; bits en view::SFX_*).
use super::acorn::{AC_DROP, AC_FLY, MAX_ACORNS};
use super::data::ACORN_MAKER;
use super::ground::CO_MELT;
use super::util::cam_contains;
use super::{Enemies, MAX_GROUND, view};

/// Estado de bellotas y enemigos de tierra al empezar el cuadro (sonidos por cambio de estado).
#[derive(Clone, Copy)]
pub(super) struct Snapshot {
    acorns: [(bool, u8); MAX_ACORNS],
    ground: [(bool, bool, u8, u8); MAX_GROUND],
}

pub(super) fn sfx_snapshot(en: &Enemies) -> Snapshot {
    Snapshot {
        acorns: en.acorns.map(|a| (a.active, a.phase)),
        ground: en.ground.map(|e| (e.active, e.floating, e.co, e.co_phase)),
    }
}

/// Sonidos que salen de un cambio de estado dentro del cuadro:
/// - ForestPlatformingLevelAcorn: Awake -> PlayLoop("level_acorn_fly"); main_cr al soltarse -> Stop(fly) y "level_acorn_drop".
/// - ForestPlatformingLevelFlowerGrunt: OnStart flotando -> "level_flowergrunt_float"; handle_float_cr al dejar de flotar
///   -> "level_flowergrunt_land".
/// - ForestPlatformingLevelBlobRunner.melt_cr: SetTrigger("Continue") -> "level_blobrunner_reform".
pub(super) fn sfx_changes(en: &mut Enemies, b: &Snapshot) {
    for (a, &(was, ph)) in en.acorns.iter().zip(b.acorns.iter()) {
        if !a.active {
            continue;
        }
        if !was {
            en.sfx |= view::SFX_ACORN_FLY;
        }
        if (!was || ph <= AC_FLY) && a.phase >= AC_DROP {
            en.sfx |= view::SFX_ACORN_FLY_STOP | view::SFX_ACORN_DROP;
        }
    }
    for (e, &(was, floating, co, phase)) in en.ground.iter().zip(b.ground.iter()) {
        if !e.active {
            continue;
        }
        if !was && e.floating {
            en.sfx |= view::SFX_GRUNT_FLOAT;
        }
        if was && floating && !e.floating {
            en.sfx |= view::SFX_GRUNT_LAND;
        }
        if was && co == CO_MELT && e.co == CO_MELT && phase == 2 && e.co_phase == 3 {
            en.sfx |= view::SFX_BLOB_REFORM;
        }
    }
}

/// Eventos PlayIdleSFX (t = 0 del clip Idle, 0.8333 s en bucle) y PlayGruntSFX (capa Grunt, 0.5 s en bucle) de la
/// maquina de bellotas: suenan si la camara la contiene con margen (100, 1000).
pub(super) fn maker_events(en: &mut Enemies, cam: &super::super::camera::Cam, dt: f32) {
    let m = &en.maker;
    if m.dying || !cam_contains(cam, (ACORN_MAKER.x, ACORN_MAKER.y), (100.0, 1000.0)) {
        return;
    }
    let (t0, t1) = (m.anim_t - dt, m.anim_t);
    let wrap = |len: f32| crate::math::floorf(t0 / len) != crate::math::floorf(t1 / len);
    if wrap(0.833_333_4) {
        en.sfx |= view::SFX_MAKER_IDLE;
    }
    if wrap(0.5) {
        en.sfx |= view::SFX_MAKER_GRUNT;
    }
}
