# Accion 153: `BaronessLevelJawbreakerMini.check_rotation_cr`

- **Archivo C#:** `BaronessLevelJawbreakerMini.cs` (linea 136, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `check_rotation_cr`
- **Parametros/Clips referenciados en C#:** `Turn`

## Codigo C# exacto
```csharp
	private IEnumerator check_rotation_cr()
	{
		while (true)
		{
			if (((targetPosition.transform.position.x < base.transform.position.x && !lookingLeft) || (targetPosition.transform.position.x > base.transform.position.x && lookingLeft)) && !isTurning)
			{
				isTurning = true;
				base.animator.SetTrigger("Turn");
				yield return base.animator.WaitForAnimationToEnd(this, "Turn");
				lookingLeft = !lookingLeft;
				isTurning = false;
			}
			yield return null;
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_blue_jawbreaker`
- **Estado `Loop_Move`** -> clip `anim_level_baroness_blue_jawbreaker_loop` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 6 cuadros: jawbreak_sm_blue_0001, jawbreak_sm_blue_0002, jawbreak_sm_blue_0003, jawbreak_sm_blue_0001, jawbreak_sm_blue_0002, jawbreak_sm_blue_0003
- **Estado `Turn`** -> clip `anim_level_baroness_blue_jawbreaker_turn` (0.4167s, loop=True, fps=12, speed=1)
  - Eventos: 0.2500s `Turn`
  - Sprites: 9 cuadros: jawbreak_sm_blue_turn_0001 .. jawbreak_sm_blue_turn_0001
- **Transiciones:**
  - `Loop_Move` -> `Turn` [inmediata] si Turn(1:0)
  - `Turn` -> `Loop_Move` [exit=1.0000] si (sin condicion)

### Controller `animator_level_baroness_waffle`
- **Estado `Waffle_Turn`** -> clip `anim_level_baroness_waffle_turn` (0.4167s, loop=False, fps=24, speed=1)
  - Eventos: 0.1667s `SoundWaffleWingflap`, 0.3750s `Turn`
  - Sprites: 20 cuadros: waffle_turn_0001 .. waffle_flap_0005
- **Estado `Waffle_Flap`** -> clip `anim_level_baroness_waffle_flap` (0.0417s, loop=True, fps=24, speed=1)
  - Sprites: 1 cuadros: waffle_flap_0005
- **Estado `Waffle_Flap_End`** -> clip `anim_level_baroness_waffle_flap_end` (0.1667s, loop=True, fps=24, speed=1)
  - Sprites: 8 cuadros: waffle_flap_0006 .. waffle_flap_0009
- **Transiciones:**
  - `Waffle_Turn` -> `Waffle_Flap` [exit=1.0000] si (sin condicion)
  - `Waffle_Flap` -> `Waffle_Flap_End` [exit=1.0000] si Turn(2:0)
  - `Waffle_Flap` -> `Waffle_Turn` [inmediata] si Turn(1:0)
