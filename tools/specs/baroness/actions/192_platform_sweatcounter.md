# Accion 192: `BaronessLevelPlatform.SweatCounter`

- **Archivo C#:** `BaronessLevelPlatform.cs` (linea 56, base `PlatformingLevelPlatformSag`)
- **Metodos incluidos:** `SweatCounter`
- **Parametros/Clips referenciados en C#:** `Sweat`

## Codigo C# exacto
```csharp
	private void SweatCounter()
	{
		if (counter < maxCounter)
		{
			counter++;
			return;
		}
		base.animator.Play("Sweat");
		counter = 0;
		maxCounter = Random.Range(4, 9);
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_platform`
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Sweat`** -> clip `anim_level_baroness_platform_sweat` (0.4167s, loop=True, fps=24, speed=1)
  - Sprites: 18 cuadros: baroness_candy_platform_sweat_0001 .. baroness_candy_platform_sweat_0009
- **Transiciones:**
  - `Sweat` -> `Off` [exit=1.0000] si (sin condicion)
