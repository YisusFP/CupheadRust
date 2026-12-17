# Accion 71: `BaronessLevelCastle.ActivateTeeth`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 697, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `ActivateTeeth`
- **Parametros/Clips referenciados en C#:** `Castle_Chase_Arms`

## Codigo C# exacto
```csharp
	private void ActivateTeeth()
	{
		base.animator.Play("Castle_Chase_Arms", 2);
		teethState = TeethState.Idle;
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_castle`
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Castle_Chase_Arms`** -> clip `anim_level_baroness_castle_phase_2_arms` (0.9583s, loop=True, fps=24, speed=1)
  - Eventos: 0.2917s `PauseScroll`, 0.4583s `HandsSound`, 0.4583s `PauseScroll`, 0.7917s `HandsSound`
  - Sprites: 92 cuadros: castle_chase_arm_bk_0001 .. castle_chase_arm_fr_0023
- **Estado `Castle_Chase_Arms_Death`** -> clip `anim_level_baroness_castle_phase_2_death_arms` (0.8333s, loop=True, fps=24, speed=1)
  - Sprites: 68 cuadros: castle_death_arm_fr_0001 .. castle_death_arm_bk_0017
- **Transiciones:**
  - `Off` -> `Castle_Chase_Arms` [inmediata] si LoopArms(1:0)
  - `Castle_Chase_Arms` -> `Castle_Chase_Arms_Death` [inmediata] si Death(1:0)
