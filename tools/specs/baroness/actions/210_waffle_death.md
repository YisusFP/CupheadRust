# Accion 210: `BaronessLevelWaffle.death_cr`

- **Archivo C#:** `BaronessLevelWaffle.cs` (linea 406, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `death_cr`
- **Parametros/Clips referenciados en C#:** `Death`, `DeathExplode`

## Codigo C# exacto
```csharp
	private IEnumerator death_cr()
	{
		pivotPoint.transform.position = originalPivotPos;
		YieldInstruction wait = new WaitForFixedUpdate();
		StartExplosions();
		Collider2D collider = GetComponent<Collider2D>();
		isDead = true;
		state = State.Dying;
		isDying = true;
		base.animator.SetTrigger("Death");
		GetComponent<Collider2D>().enabled = false;
		yield return CupheadTime.WaitForSeconds(this, 1f);
		base.animator.SetBool("DeathExplode", true);
		bool explodeDeath = true;
		float untilDestroy = 1500f;
		StartCoroutine(destroyMouth_cr());
		while (explodeDeath)
		{
			collider.enabled = false;
			for (int i = 0; i < diagonalPieces.Length; i++)
			{
				diagonalPieces[i].distanceFromCenter = Vector3.Distance(diagonalPieces[i].wafflepiece.transform.localPosition, mouth.transform.localPosition);
				diagonalPieces[i].wafflepiece.GetComponent<Collider2D>().enabled = false;
				diagonalPieces[i].wafflepiece.transform.localPosition += diagonalPieces[i].direction * 700f * CupheadTime.FixedDelta;
				if (diagonalPieces[i].distanceFromCenter >= untilDestroy)
				{
					explodeDeath = false;
					break;
				}
			}
			for (int j = 0; j < straightPieces.Length; j++)
			{
				straightPieces[j].distanceFromCenter = Vector3.Distance(straightPieces[j].wafflepiece.transform.localPosition, mouth.transform.localPosition);
				straightPieces[j].wafflepiece.GetComponent<Collider2D>().enabled = false;
				straightPieces[j].wafflepiece.transform.localPosition += straightPieces[j].direction * 700f * CupheadTime.FixedDelta;
				if (straightPieces[j].distanceFromCenter >= untilDestroy)
				{
					explodeDeath = false;
					break;
				}
			}
			yield return wait;
		}
		Die();
		yield return null;
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_blue_jawbreaker`
- **Estado `Death`** -> clip `anim_level_baroness_blue_jawbreaker_death1` (0.2083s, loop=False, fps=24, speed=1)
  - Sprites: 1 cuadros: jawbreak_sm_blue_death_0001
- **Estado `Death_End`** -> clip `anim_level_baroness_blue_jawbreaker_death2` (0.4167s, loop=False, fps=12, speed=1)
  - Sprites: 10 cuadros: jawbreak_sm_blue_death_0002 .. jawbreak_sm_blue_death_0006
- **Transiciones:**
  - `Death` -> `Death_End` [exit=0.0000] si (sin condicion)

### Controller `animator_level_baroness_candycorn`
- **Estado `Death_Start`** -> clip `anim_level_baroness_large_candycorn_death_start` (0.5000s, loop=False, fps=24, speed=1)
  - Sprites: 20 cuadros: candycorn_death_0001 .. candycorn_death_0010
- **Estado `Death`** -> clip `anim_level_baroness_large_candycorn_death` (1.0000s, loop=True, fps=24, speed=1)
  - Sprites: 32 cuadros: candycorn_death_0011 .. candycorn_death_0026
- **Transiciones:**
  - `Death_Start` -> `Death` [exit=1.0000] si (sin condicion)

### Controller `animator_level_baroness_castle`
- **Estado `Castle_Death_Easy`** -> clip `anim_level_baroness_castle_death_easy` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 12 cuadros: baroness_castle_easy_death_0001 .. baroness_castle_easy_death_back_0003
- **Estado `Castle_Death`** -> clip `anim_level_baroness_castle_phase_2_death` (1.0000s, loop=True, fps=24, speed=1)
  - Collider `CastleBlack` `cid=212:m_Enabled`: 0.0000s:0.0
  - Collider `CastleWall (1)` `cid=212:m_Enabled`: 0.0000s:1.0
  - Collider `CastleWall (1)` `localPosition`: 0.0000s:(-25,-55) -> 0.5000s:(18,-96) -> 0.7083s:(27,-83) -> 0.8333s:(21,-66)
  - Collider `CastleWall` `localPosition`: 0.0000s:(2,-39) -> 0.9583s:(2,-39)
  - Sprites: 94 cuadros: castle_death_0013 .. baroness_castle_idle_wall_0004
- **Estado `Castle_Chase_Arms`** -> clip `anim_level_baroness_castle_phase_2_arms` (0.9583s, loop=True, fps=24, speed=1)
  - Eventos: 0.2917s `PauseScroll`, 0.4583s `HandsSound`, 0.4583s `PauseScroll`, 0.7917s `HandsSound`
  - Sprites: 92 cuadros: castle_chase_arm_bk_0001 .. castle_chase_arm_fr_0023
- **Estado `Castle_Chase_Arms_Death`** -> clip `anim_level_baroness_castle_phase_2_death_arms` (0.8333s, loop=True, fps=24, speed=1)
  - Sprites: 68 cuadros: castle_death_arm_fr_0001 .. castle_death_arm_bk_0017
- **Transiciones:**
  - `Castle_Chase_Arms` -> `Castle_Chase_Arms_Death` [inmediata] si Death(1:0)

### Controller `animator_level_baroness_cupcake`
- **Estado `Cupcake_Death`** -> clip `anim_level_baroness_cupcake_death` (1.8750s, loop=False, fps=24, speed=1)
  - Collider `BoxCollider` `cid=61:m_Enabled`: 0.0000s:0.0
  - Sprites: 90 cuadros: cupcake_death_0001 .. cupcake_death_0045

### Controller `animator_level_baroness_green_jellybean`
- **Estado `Jellybean_Death_A`** -> clip `anim_level_baroness_green_jellybean_death_a` (0.1667s, loop=False, fps=24, speed=1)
  - Eventos: 0.1250s `DeathComplete`
  - Sprites: 8 cuadros: jellybean_death_a_0001 .. jellybean_death_a_0004
- **Estado `Jellybean_Death_B`** -> clip `anim_level_baroness_green_jellybean_death_b` (0.1667s, loop=False, fps=24, speed=1)
  - Eventos: 0.1250s `DeathComplete`
  - Sprites: 8 cuadros: jellybean_death_b_0001 .. jellybean_death_b_0004

### Controller `animator_level_baroness_mini_candycorn_death`
- **Estado `anim_level_baroness_mini_candycorn_death_effect`** -> clip `anim_level_baroness_mini_candycorn_death_effect` (0.7083s, loop=True, fps=24, speed=1)
  - Eventos: 0.6667s `OnEffectComplete`
  - Sprites: 32 cuadros: candycorn_mini_death_0001 .. candycorn_mini_death_0016

### Controller `animator_level_baroness_pink_jellybean`
- **Estado `Jellybean_Death_A`** -> clip `anim_level_baroness_pink_jellybean_death_a` (0.1667s, loop=True, fps=24, speed=1)
  - Eventos: 0.1250s `DeathComplete`
  - Sprites: 8 cuadros: pink_jellybean_death_a_0001 .. pink_jellybean_death_a_0004
- **Estado `Jellybean_Death_B`** -> clip `anim_level_baroness_pink_jellybean_death_b` (0.1667s, loop=True, fps=24, speed=1)
  - Eventos: 0.1250s `DeathComplete`
  - Sprites: 8 cuadros: pink_jellybean_death_b_0001 .. pink_jellybean_death_b_0004

### Controller `animator_level_baroness_the_baroness`
- **Estado `Baroness_Death`** -> clip `anim_level_baroness_baroness_death` (0.9583s, loop=True, fps=24, speed=1)
  - Sprites: 38 cuadros: baroness_death_0001 .. baroness_death_0014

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
