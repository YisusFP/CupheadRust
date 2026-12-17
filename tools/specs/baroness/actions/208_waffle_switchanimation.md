# Accion 208: `BaronessLevelWaffle.switchAnimation`

- **Archivo C#:** `BaronessLevelWaffle.cs` (linea 394, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `switchAnimation`
- **Parametros/Clips referenciados en C#:** `Split`

## Codigo C# exacto
```csharp
	private void switchAnimation()
	{
		switchedOn = true;
		base.animator.SetBool("Split", true);
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_waffle`
- **Estado `Waffle_Return`** -> clip `anim_level_baroness_waffle_return` (0.6250s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `SoundWaffleReform`
  - Sprites: 30 cuadros: waffle_return_0001 .. waffle_return_0016
- **Estado `Empty`** -> clip `None` (speed=1)
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Waffle_Explode_Mouth`** -> clip `anim_level_baroness_waffle_explode_mouth` (0.3750s, loop=True, fps=24, speed=1)
  - Sprites: 18 cuadros: waffle_mouth_0001 .. waffle_mouth_0009
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Waffle_Explode_Pieces`** -> clip `anim_level_baroness_waffle_explode_pieces` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 36 cuadros: waffle_diagleft_0001 .. waffle_down_0003
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Waffle_Explode_Eyes`** -> clip `anim_level_baroness_waffle_explode_eyes` (0.3750s, loop=True, fps=24, speed=1)
  - Sprites: 36 cuadros: waffle_eye_l_0001 .. waffle_eye_r_0009
- **Transiciones:**
  - `Empty` -> `Waffle_Return` [inmediata] si Split(2:0)
  - `Off` -> `Waffle_Explode_Mouth` [inmediata] si Split(1:0)
  - `Waffle_Explode_Mouth` -> `Off` [inmediata] si Split(2:0)
  - `Off` -> `Waffle_Explode_Pieces` [inmediata] si Split(1:0)
  - `Waffle_Explode_Pieces` -> `Off` [inmediata] si Split(2:0)
  - `Off` -> `Waffle_Explode_Eyes` [inmediata] si Split(1:0)
  - `Waffle_Explode_Eyes` -> `Off` [inmediata] si Split(2:0)
