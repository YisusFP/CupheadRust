# Plan: niveles de avion (Tutorial de avion e Hilda Berg)

Todo se hace 1:1 contra el codigo decompilado. Primero el avion del jugador (comun a los dos niveles), luego cada nivel.

## Etapa 1 - Avion del jugador (core/src/plane/)
- [x] Movimiento: `PlanePlayerMotor.cs` -> `plane/motor.rs` (velocidad 520/720, diagonal 0.75, perseguir objetivo con Lerp 15, stun de 0.15 s, recorte con margenes). Con pruebas.
- [ ] Controlador (`PlanePlayerController.cs`): vida, dano, revivir, encogerse (Shrunk).
- [ ] Armas: `PlaneWeaponPeashot`, bomba (`PlaneWeaponBomb*`), ataque EX y super.
- [ ] Parry del avion (`PlanePlayerParryController.cs`).
- [ ] Animaciones (`PlanePlayerAnimationController.cs`, 880 lineas) y colisiones (`PlanePlayerColliderManager.cs`).
- [ ] Atlas del avion (Cuphead y Mugman) con las herramientas de `tools/`.

## Etapa 2 - Tutorial de avion (`ShmupTutorialLevel`, escena `scene_level_shmup_tutorial`)
- [ ] Volcar la escena (objetos, posiciones, letreros, salida `ShmupTutorialExitSign`).
- [ ] Conectar con el mapa (entrada `w1_plane_tutorial`, posicion de regreso).

## Etapa 3 - Hilda Berg (`FlyingBlimpLevel`, escena `scene_level_flying_blimp`)
- [ ] Fases y propiedades (`LevelProperties.FlyingBlimp`).
- [ ] Hilda (`FlyingBlimpLevelBlimpLady`, ~1000 lineas), luna (`MoonLady`), enemigos, estrellas, UFO, tornado, Geminis.
- [ ] Fondos con scroll y desvanecidos.
- [ ] Audio y conexion al mapa.

## Reglas
Un cambio a la vez, archivos de 200-350 lineas, el core no sabe de SDL, y se actualiza MAPA.md al terminar cada etapa.
