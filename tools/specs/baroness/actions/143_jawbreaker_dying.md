# Accion 143: `BaronessLevelJawbreaker.dying_cr`

- **Archivo C#:** `BaronessLevelJawbreaker.cs` (linea 250, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `dying_cr`
- **Parametros/Clips referenciados en C#:** `Dead`, `Death`

## Codigo C# exacto
```csharp
	public IEnumerator dying_cr()
	{
		StartExplosions();
		isDying = true;
		base.transform.rotation = Quaternion.identity;
		base.animator.SetTrigger("Dead");
		GetComponent<Collider2D>().enabled = false;
		yield return base.animator.WaitForAnimationToEnd(this, "Death");
		BaronessLevelJawbreakerGhost ghost = Object.Instantiate(ghostPrefab);
		ghost.transform.position = base.transform.position;
		Die();
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_blue_jawbreaker`
- **Estado `Death`** -> clip `anim_level_baroness_blue_jawbreaker_death1` (0.2083s, loop=False, fps=24, speed=1)
  - Sprites: 1 cuadros: jawbreak_sm_blue_death_0001
- **Estado `Death_End`** -> clip `anim_level_baroness_blue_jawbreaker_death2` (0.4167s, loop=False, fps=12, speed=1)
  - Sprites: 10 cuadros: jawbreak_sm_blue_death_0002 .. jawbreak_sm_blue_death_0006
- **Estado `Dead`** -> clip `None` (speed=1)
- **Transiciones:**
  - `Death` -> `Death_End` [exit=0.0000] si (sin condicion)
  - `Death_End` -> `Dead` [exit=0.0000] si (sin condicion)

### Controller `animator_level_baroness_candycorn`
- **Estado `Death_Start`** -> clip `anim_level_baroness_large_candycorn_death_start` (0.5000s, loop=False, fps=24, speed=1)
  - Sprites: 20 cuadros: candycorn_death_0001 .. candycorn_death_0010
- **Estado `Death`** -> clip `anim_level_baroness_large_candycorn_death` (1.0000s, loop=True, fps=24, speed=1)
  - Sprites: 32 cuadros: candycorn_death_0011 .. candycorn_death_0026
- **Transiciones:**
  - `Death_Start` -> `Death` [exit=1.0000] si (sin condicion)

### Controller `animator_level_baroness_castle`
- **Estado `Castle_Chase_Arms`** -> clip `anim_level_baroness_castle_phase_2_arms` (0.9583s, loop=True, fps=24, speed=1)
  - Eventos: 0.2917s `PauseScroll`, 0.4583s `HandsSound`, 0.4583s `PauseScroll`, 0.7917s `HandsSound`
  - Sprites: 92 cuadros: castle_chase_arm_bk_0001 .. castle_chase_arm_fr_0023
- **Estado `Castle_Chase_Arms_Death`** -> clip `anim_level_baroness_castle_phase_2_death_arms` (0.8333s, loop=True, fps=24, speed=1)
  - Sprites: 68 cuadros: castle_death_arm_fr_0001 .. castle_death_arm_bk_0017
- **Transiciones:**
  - `Castle_Chase_Arms` -> `Castle_Chase_Arms_Death` [inmediata] si Death(1:0)

### Controller `animator_level_baroness_waffle`
- **Estado `Waffle_Flap_Start`** -> clip `anim_level_baroness_waffle_flap_start` (0.1667s, loop=True, fps=24, speed=1)
  - Eventos: 0.0000s `SoundWaffleWingflap`
  - Sprites: 8 cuadros: waffle_flap_0001 .. waffle_flap_0004
- **Estado `Waffle_Turn`** -> clip `anim_level_baroness_waffle_turn` (0.4167s, loop=False, fps=24, speed=1)
  - Eventos: 0.1667s `SoundWaffleWingflap`, 0.3750s `Turn`
  - Sprites: 20 cuadros: waffle_turn_0001 .. waffle_flap_0005
- **Estado `Waffle_Death`** -> clip `anim_level_baroness_waffle_pain` (0.5833s, loop=True, fps=24, speed=1)
  - Sprites: 24 cuadros: waffle_pain_0001 .. waffle_pain_0012
- **Estado `Waffle_Explode_Death`** -> clip `anim_level_baroness_waffle_death_a` (0.8750s, loop=False, fps=24, speed=1)
  - Sprites: 42 cuadros: waffle_death_a_0012 .. waffle_death_a_0020
- **Estado `Waffle_Flap`** -> clip `anim_level_baroness_waffle_flap` (0.0417s, loop=True, fps=24, speed=1)
  - Sprites: 1 cuadros: waffle_flap_0005
- **Estado `Waffle_Flap_End`** -> clip `anim_level_baroness_waffle_flap_end` (0.1667s, loop=True, fps=24, speed=1)
  - Sprites: 8 cuadros: waffle_flap_0006 .. waffle_flap_0009
- **Transiciones:**
  - `Waffle_Flap_Start` -> `Waffle_Flap` [exit=1.0000] si (sin condicion)
  - `Waffle_Flap_Start` -> `Waffle_Death` [inmediata] si Death(1:0)
  - `Waffle_Turn` -> `Waffle_Flap` [exit=1.0000] si (sin condicion)
  - `Waffle_Turn` -> `Waffle_Death` [inmediata] si Death(1:0)
  - `Waffle_Death` -> `Waffle_Explode_Death` [exit=1.0000] si DeathExplode(1:0)
  - `Waffle_Flap` -> `Waffle_Death` [inmediata] si Death(1:0)
  - `Waffle_Flap` -> `Waffle_Flap_End` [exit=1.0000] si Turn(2:0)
  - `Waffle_Flap` -> `Waffle_Turn` [inmediata] si Turn(1:0)
  - `Waffle_Flap_End` -> `Waffle_Flap_Start` [exit=1.0000] si (sin condicion)
  - `Waffle_Flap_End` -> `Waffle_Death` [inmediata] si Death(1:0)
