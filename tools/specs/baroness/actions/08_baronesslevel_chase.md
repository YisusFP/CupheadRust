# Accion 08: `BaronessLevel.chase_cr`

- **Archivo C#:** `BaronessLevel.cs` (linea 300, base `Level`)
- **Metodos incluidos:** `chase_cr`

## Codigo C# exacto
```csharp
	private IEnumerator chase_cr()
	{
		castle.StartChase();
		yield return null;
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_castle`
- **Estado `Castle_Chase`** -> clip `anim_level_baroness_castle_chase` (0.8750s, loop=True, fps=24, speed=1)
  - Eventos: 0.4583s `OpenTeeth`, 0.6667s `CloseTeeth`
  - Collider `CastleBlack` `localPosition`: 0.0000s:(-0.4,-0.2) -> 0.8333s:(-0.4,-0.2)
  - Sprites: 336 cuadros: castle_chase_a_0001 .. top_baroness_chase_0021
- **Estado `Castle_Chase_Arms`** -> clip `anim_level_baroness_castle_phase_2_arms` (0.9583s, loop=True, fps=24, speed=1)
  - Eventos: 0.2917s `PauseScroll`, 0.4583s `HandsSound`, 0.4583s `PauseScroll`, 0.7917s `HandsSound`
  - Sprites: 92 cuadros: castle_chase_arm_bk_0001 .. castle_chase_arm_fr_0023
- **Estado `Castle_Chase_Arms_Death`** -> clip `anim_level_baroness_castle_phase_2_death_arms` (0.8333s, loop=True, fps=24, speed=1)
  - Sprites: 68 cuadros: castle_death_arm_fr_0001 .. castle_death_arm_bk_0017
- **Transiciones:**
  - `Castle_Chase_Arms` -> `Castle_Chase_Arms_Death` [inmediata] si Death(1:0)
