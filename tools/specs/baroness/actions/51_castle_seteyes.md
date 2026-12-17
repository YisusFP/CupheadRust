# Accion 51: `BaronessLevelCastle.SetEyes`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 283, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `SetEyes`
- **Parametros/Clips referenciados en C#:** `ToCastleLoop`

## Codigo C# exacto
```csharp
	private void SetEyes()
	{
		base.animator.SetBool("ToCastleLoop", true);
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_castle`
- **Estado `Castle_Open_Loop`** -> clip `anim_level_baroness_castle_open_loop` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 24 cuadros: baroness_castle_open_loop_0001 .. baroness_castle_open_loop_bottom_0003
- **Estado `Castle_Close`** -> clip `anim_level_baroness_castle_close` (0.4167s, loop=True, fps=24, speed=1)
  - Sprites: 40 cuadros: baroness_castle_open_0010 .. baroness_castle_open_black_0001
- **Estado `Closed`** -> clip `None` (speed=1)
- **Estado `Castle_Open_Eyes_Loop`** -> clip `anim_level_baroness_castle_eyes_open_loop` (0.5000s, loop=True, fps=24, speed=1)
  - Sprites: 48 cuadros: baroness_castle_eyes_loop_0001 .. baroness_castle_eyes_loop_top_0012
- **Transiciones:**
  - `Castle_Open_Loop` -> `Castle_Close` [inmediata] si ToCastleLoop(2:0)
  - `Closed` -> `Castle_Open_Eyes_Loop` [inmediata] si ToCastleLoop(1:0)
  - `Castle_Open_Eyes_Loop` -> `Closed` [inmediata] si ToCastleLoop(2:0)
