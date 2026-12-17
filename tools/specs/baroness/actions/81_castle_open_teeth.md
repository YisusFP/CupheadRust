# Accion 81: `BaronessLevelCastle.open_teeth_cr`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 782, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `open_teeth_cr`
- **Parametros/Clips referenciados en C#:** `TeethOpen`

## Codigo C# exacto
```csharp
	private IEnumerator open_teeth_cr()
	{
		if (teethState == TeethState.StartOpen)
		{
			teethState = TeethState.Open;
			base.animator.SetBool("TeethOpen", true);
			yield return CupheadTime.WaitForSeconds(this, 1f);
			BaronessLevelPeppermint peppermint = UnityEngine.Object.Instantiate(peppermintPrefab);
			peppermint.Init(speed: base.properties.CurrentState.peppermint.peppermintSpeed, pos: emergePoint.position);
			yield return CupheadTime.WaitForSeconds(this, 0.5f);
			teethState = TeethState.Off;
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_castle`
- **Estado `Castle_Open`** -> clip `anim_level_baroness_castle_open` (0.4167s, loop=False, fps=24, speed=1)
  - Eventos: 0.3750s `SetEyes`
  - Sprites: 38 cuadros: baroness_castle_open_0001 .. baroness_castle_open_black_0009
- **Estado `Castle_Open_Loop`** -> clip `anim_level_baroness_castle_open_loop` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 24 cuadros: baroness_castle_open_loop_0001 .. baroness_castle_open_loop_bottom_0003
- **Estado `Closed`** -> clip `None` (speed=1)
- **Estado `Castle_Open_Eyes_Loop 0`** -> clip `anim_level_baroness_castle_eyes_open_loop` (0.5000s, loop=True, fps=24, speed=1)
  - Sprites: 48 cuadros: baroness_castle_eyes_loop_0001 .. baroness_castle_eyes_loop_top_0012
- **Estado `Castle_Open_Eyes_Loop`** -> clip `anim_level_baroness_castle_eyes_open_loop` (0.5000s, loop=True, fps=24, speed=1)
  - Sprites: 48 cuadros: baroness_castle_eyes_loop_0001 .. baroness_castle_eyes_loop_top_0012
- **Estado `Castle_Teeth_Open`** -> clip `anim_level_baroness_castle_teeth_open` (0.2500s, loop=False, fps=24, speed=1)
  - Eventos: 0.2083s `HideTeeth`
  - Sprites: 10 cuadros: castle_teeth_open_0001 .. castle_teeth_open_0005
- **Estado `Castle_Teeth_Close`** -> clip `anim_level_baroness_castle_teeth_close` (0.2083s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `ShowTeeth`
  - Sprites: 10 cuadros: castle_teeth_close_0001 .. castle_teeth_close_0005
- **Estado `Teeth_Off_Open`** -> clip `None` (speed=1)
- **Transiciones:**
  - `Castle_Open` -> `Castle_Open_Loop` [exit=1.0000] si (sin condicion)
  - `Closed` -> `Castle_Open_Eyes_Loop` [inmediata] si ToCastleLoop(1:0)
  - `Closed` -> `Castle_Teeth_Open` [inmediata] si TeethOpen(1:0)
  - `Castle_Open_Eyes_Loop` -> `Closed` [inmediata] si ToCastleLoop(2:0)
  - `Castle_Teeth_Open` -> `Teeth_Off_Open` [exit=1.0000] si (sin condicion)
  - `Castle_Teeth_Close` -> `Closed` [exit=1.0000] si (sin condicion)
  - `Teeth_Off_Open` -> `Castle_Teeth_Close` [inmediata] si TeethOpen(2:0)
