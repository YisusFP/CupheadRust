# Accion 203: `BaronessLevelWaffle.turn_cr`

- **Archivo C#:** `BaronessLevelWaffle.cs` (linea 270, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `turn_cr`, `Turn`
- **Parametros/Clips referenciados en C#:** `Turn`, `Waffle_Turn`

## Codigo C# exacto
```csharp
	private IEnumerator turn_cr()
	{
		base.animator.SetBool("Turn", true);
		yield return base.animator.WaitForAnimationToEnd(this, "Waffle_Turn");
		base.animator.SetBool("Turn", false);
		check = true;
		yield return null;
	}

	private void Turn()
	{
		base.transform.SetScale(0f - base.transform.localScale.x, 1f, 1f);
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

### Controller `animator_level_baroness_candycorn`
- **Estado `Turn_A`** -> clip `anim_level_baroness_large_candycorn_turn_a` (1.3333s, loop=False, fps=24, speed=1)
  - Sprites: 64 cuadros: candycorn_turn_a_0001 .. candycorn_turn_a_0032
- **Estado `Turn_Between`** -> clip `anim_level_baroness_large_candycorn_turn_between` (0.2917s, loop=False, fps=24, speed=1)
  - Eventos: 0.0417s `SoundCandyCornBite`
  - Sprites: 14 cuadros: candycorn_turn_a_0015 .. candycorn_turn_b_0006
- **Estado `Turn_B`** -> clip `anim_level_baroness_large_candycorn_turn_b` (0.1667s, loop=False, fps=24, speed=1)
  - Sprites: 8 cuadros: candycorn_turn_b_0007 .. candycorn_turn_b_0010
- **Estado `Turn_End`** -> clip `anim_level_baroness_large_candycorn_turn_end` (0.2917s, loop=False, fps=24, speed=1)
  - Sprites: 14 cuadros: candycorn_turn_b_0011 .. candycorn_turn_b_0017
- **Transiciones:**
  - `Turn_A` -> `Turn_Between` [exit=1.0000] si (sin condicion)
  - `Turn_Between` -> `Turn_B` [exit=1.0000] si (sin condicion)
  - `Turn_B` -> `Turn_End` [exit=1.0000] si (sin condicion)
  - `Turn_End` -> `Turn_A` [exit=1.0000] si (sin condicion)

### Controller `animator_level_baroness_waffle`
- **Estado `Waffle_Return`** -> clip `anim_level_baroness_waffle_return` (0.6250s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `SoundWaffleReform`
  - Sprites: 30 cuadros: waffle_return_0001 .. waffle_return_0016
- **Estado `Waffle_Turn`** -> clip `anim_level_baroness_waffle_turn` (0.4167s, loop=False, fps=24, speed=1)
  - Eventos: 0.1667s `SoundWaffleWingflap`, 0.3750s `Turn`
  - Sprites: 20 cuadros: waffle_turn_0001 .. waffle_flap_0005
- **Estado `Waffle_Death`** -> clip `anim_level_baroness_waffle_pain` (0.5833s, loop=True, fps=24, speed=1)
  - Sprites: 24 cuadros: waffle_pain_0001 .. waffle_pain_0012
- **Estado `Waffle_Flap`** -> clip `anim_level_baroness_waffle_flap` (0.0417s, loop=True, fps=24, speed=1)
  - Sprites: 1 cuadros: waffle_flap_0005
- **Estado `Waffle_Flap_End`** -> clip `anim_level_baroness_waffle_flap_end` (0.1667s, loop=True, fps=24, speed=1)
  - Sprites: 8 cuadros: waffle_flap_0006 .. waffle_flap_0009
- **Transiciones:**
  - `Waffle_Return` -> `Waffle_Flap` [exit=1.0000] si (sin condicion)
  - `Waffle_Turn` -> `Waffle_Flap` [exit=1.0000] si (sin condicion)
  - `Waffle_Turn` -> `Waffle_Death` [inmediata] si Death(1:0)
  - `Waffle_Flap` -> `Waffle_Death` [inmediata] si Death(1:0)
  - `Waffle_Flap` -> `Waffle_Flap_End` [exit=1.0000] si Turn(2:0)
  - `Waffle_Flap` -> `Waffle_Turn` [inmediata] si Turn(1:0)
  - `Waffle_Flap_End` -> `Waffle_Death` [inmediata] si Death(1:0)
