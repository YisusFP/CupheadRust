# Plan: Ribby & Croaks (ranas) y Cagney Carnation (flor)

1:1 contra el decompilado. Solo Normal por ahora (la dificultad aun no afecta niveles).
Escenas: `scene_level_frogs`, `scene_level_flower`.

## Ranas (`FrogsLevel*.cs`, ~2200 lineas)
- [x] Propiedades Normal (`core/src/levels/frogs/consts.rs`).
- [ ] Director (`FrogsLevel.cs`): estados Main / Roll / Morph, orden de patrones, esperas entre ranas.
- [ ] Rana alta (`FrogsLevelTall` + `TallFirefly` + `TallFireflyRoot`): ventilador (fan) con fuerza al jugador, luciernagas.
- [ ] Rana baja (`FrogsLevelShort`): rage (balas + parry), clap (balas por angulos), rodar.
- [ ] Morph (`FrogsLevelMorphed` + `MorphedSlot/Coin/Switch`, Snake/Bison/Tiger/Oni bullets) y Demon (`DemonTrigger`, llamas parry).
- [ ] Sprites/atlas, fondo, audio, C++ renderer, conexion al mapa (`w1_frogs`).

## Flor (`FlowerLevel*.cs`, ~3000 lineas)
- [ ] Propiedades (`LevelProperties.Flower`, linea 8561).
- [ ] Director (`FlowerLevel.cs`), flor (`FlowerLevelFlower.cs`, 808 lineas), manos de enredadera, plataformas.
- [ ] Ataques: semillas (Seed/Chomper/Enemy), polen, boomerang, mini flores, Venus, nubes bomba.
- [ ] Sprites/atlas, fondo, audio, C++ renderer, conexion al mapa.
