# Accion 33: `SlimeLevelTinySlime.Death`

- **Archivo C#:** `SlimeLevelTinySlime.cs` (linea 168, base `AbstractCollidableObject`)
- **Metodos incluidos:** `Death`
- **Parametros/Clips referenciados en C#:** `Melt`

## Codigo C# exacto
```csharp
	private void Death()
	{
		StopAllCoroutines();
		GetComponent<Collider2D>().enabled = false;
		base.animator.Play("Melt");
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

### Controller `animator_level_slime_tombstone`
- **Estado `Death`** -> clip `anim_level_slime_tombstone_death` (0.4167s, loop=True, fps=24, speed=1)
  - Sprites: 18 cuadros: slime_tomb_death_0001 .. slime_tomb_death_0002
