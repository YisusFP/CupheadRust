# Accion 22: `SlimeLevelSlime.transformToTombstone_cr`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 452, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `transformToTombstone_cr`
- **Parametros/Clips referenciados en C#:** `Death_Loop`

## Codigo C# exacto
```csharp
	private IEnumerator transformToTombstone_cr()
	{
		yield return base.animator.WaitForAnimationToStart(this, "Death_Loop");
		yield return CupheadTime.WaitForSeconds(this, 3.5f);
		tombStone.StartIntro(base.transform.position.x);
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_slime_big_slime`
- **Estado `Death_Loop`** -> clip `anim_level_slime_big_slime_death_loop` (1.0000s, loop=True, fps=24, speed=1)
  - Eventos: 0.0000s `BigDeathAudio` -> sfx=['slime_big_death', 'slime_big_death_voice']
  - Sprites: 40 cuadros: lg_slime_death_0017 .. lg_slime_death_0016
- **Estado `Death_Falling`** -> clip `anim_level_slime_big_slime_death_falling` (0.1667s, loop=True, fps=24, speed=1)
  - Sprites: 8 cuadros: lg_slime_falling_death_0001 .. lg_slime_falling_death_0002
- **Estado `Death_Ground`** -> clip `anim_level_slime_big_slime_death_ground` (0.5417s, loop=False, fps=24, speed=1)
  - Sprites: 22 cuadros: lg_slime_death_0006 .. lg_slime_death_0016
- **Estado `Death_Early_Knockout`** -> clip `anim_level_slime_big_slime_death_early_knockout` (1.3750s, loop=False, fps=24, speed=1)
  - Sprites: 66 cuadros: lg_slime_hurt_0001 .. lg_slime_death_0016
- **Transiciones:**
  - `Death_Falling` -> `Death_Loop` [inmediata] si Continue(1:0)
  - `Death_Ground` -> `Death_Loop` [exit=0.0000] si (sin condicion)
  - `Death_Early_Knockout` -> `Death_Loop` [exit=0.0000] si (sin condicion)
