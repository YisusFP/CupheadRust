# Accion 152: `BaronessLevelJawbreakerMini.Turn`

- **Archivo C#:** `BaronessLevelJawbreakerMini.cs` (linea 131, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `Turn`

## Codigo C# exacto
```csharp
	private void Turn()
	{
		sprite.transform.SetScale(0f - sprite.transform.localScale.x, 1f, 1f);
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_blue_jawbreaker`
- **Estado `Turn`** -> clip `anim_level_baroness_blue_jawbreaker_turn` (0.4167s, loop=True, fps=12, speed=1)
  - Eventos: 0.2500s `Turn`
  - Sprites: 9 cuadros: jawbreak_sm_blue_turn_0001 .. jawbreak_sm_blue_turn_0001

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
