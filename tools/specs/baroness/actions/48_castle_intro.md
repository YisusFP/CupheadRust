# Accion 48: `BaronessLevelCastle.intro_cr`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 243, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `intro_cr`
- **AudioManager:** `level_baroness_castle_gate_open`
- **Parametros/Clips referenciados en C#:** `Castle_Open`, `Continue`, `level_baroness_castle_gate_open`

## Codigo C# exacto
```csharp
	private IEnumerator intro_cr()
	{
		yield return CupheadTime.WaitForSeconds(this, 0.6f);
		baronessPhase1.animator.SetTrigger("Continue");
		yield return CupheadTime.WaitForSeconds(this, 2f);
		base.animator.Play("Castle_Open");
		AudioManager.Play("level_baroness_castle_gate_open");
		yield return base.animator.WaitForAnimationToEnd(this, "Castle_Open");
		yield return CupheadTime.WaitForSeconds(this, 1.5f);
		state = State.Idle;
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_castle`
- **Estado `Castle_Open`** -> clip `anim_level_baroness_castle_open` (0.4167s, loop=False, fps=24, speed=1)
  - Eventos: 0.3750s `SetEyes`
  - Sprites: 38 cuadros: baroness_castle_open_0001 .. baroness_castle_open_black_0009
- **Estado `Castle_Open_Loop`** -> clip `anim_level_baroness_castle_open_loop` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 24 cuadros: baroness_castle_open_loop_0001 .. baroness_castle_open_loop_bottom_0003
- **Transiciones:**
  - `Castle_Open` -> `Castle_Open_Loop` [exit=1.0000] si (sin condicion)

### Controller `animator_level_baroness_the_baroness`
- **Estado `Baroness_Intro_Start`** -> clip `anim_level_baroness_baroness_intro_start` (0.0417s, loop=True, fps=24, speed=1)
  - Sprites: 1 cuadros: baroness_intro_0001
- **Estado `Baroness_Intro`** -> clip `anim_level_baroness_baroness_intro` (2.9167s, loop=False, fps=24, speed=1)
  - Eventos: 0.3333s `SoundVoiceIntroA`, 0.8750s `SoundVoiceIntroB`, 2.5833s `SoundVoiceEffort`
  - Sprites: 116 cuadros: baroness_intro_0002 .. baroness_intro_0056
- **Transiciones:**
  - `Baroness_Intro_Start` -> `Baroness_Intro` [exit=1.0000] si Continue(1:0)
