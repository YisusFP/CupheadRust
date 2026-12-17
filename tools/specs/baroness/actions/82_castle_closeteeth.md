# Accion 82: `BaronessLevelCastle.CloseTeeth`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 796, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `CloseTeeth`
- **Parametros/Clips referenciados en C#:** `TeethOpen`

## Codigo C# exacto
```csharp
	private void CloseTeeth()
	{
		if (teethState == TeethState.Off)
		{
			base.animator.SetBool("TeethOpen", false);
			teethState = TeethState.Idle;
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_castle`
- **Estado `Closed`** -> clip `None` (speed=1)
- **Estado `Castle_Teeth_Open`** -> clip `anim_level_baroness_castle_teeth_open` (0.2500s, loop=False, fps=24, speed=1)
  - Eventos: 0.2083s `HideTeeth`
  - Sprites: 10 cuadros: castle_teeth_open_0001 .. castle_teeth_open_0005
- **Estado `Castle_Teeth_Close`** -> clip `anim_level_baroness_castle_teeth_close` (0.2083s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `ShowTeeth`
  - Sprites: 10 cuadros: castle_teeth_close_0001 .. castle_teeth_close_0005
- **Estado `Teeth_Off_Open`** -> clip `None` (speed=1)
- **Transiciones:**
  - `Closed` -> `Castle_Teeth_Open` [inmediata] si TeethOpen(1:0)
  - `Castle_Teeth_Open` -> `Teeth_Off_Open` [exit=1.0000] si (sin condicion)
  - `Castle_Teeth_Close` -> `Closed` [exit=1.0000] si (sin condicion)
  - `Teeth_Off_Open` -> `Castle_Teeth_Close` [inmediata] si TeethOpen(2:0)
