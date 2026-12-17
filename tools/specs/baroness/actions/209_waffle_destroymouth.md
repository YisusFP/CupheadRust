# Accion 209: `BaronessLevelWaffle.destroyMouth_cr`

- **Archivo C#:** `BaronessLevelWaffle.cs` (linea 400, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `destroyMouth_cr`
- **Parametros/Clips referenciados en C#:** `Waffle_Explode_Death`

## Codigo C# exacto
```csharp
	private IEnumerator destroyMouth_cr()
	{
		yield return base.animator.WaitForAnimationToEnd(this, "Waffle_Explode_Death");
		mouth.GetComponent<Collider2D>().enabled = false;
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_waffle`
- **Estado `Waffle_Death`** -> clip `anim_level_baroness_waffle_pain` (0.5833s, loop=True, fps=24, speed=1)
  - Sprites: 24 cuadros: waffle_pain_0001 .. waffle_pain_0012
- **Estado `Waffle_Explode_Death`** -> clip `anim_level_baroness_waffle_death_a` (0.8750s, loop=False, fps=24, speed=1)
  - Sprites: 42 cuadros: waffle_death_a_0012 .. waffle_death_a_0020
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Off`** -> clip `None` (speed=1)
- **Transiciones:**
  - `Waffle_Death` -> `Waffle_Explode_Death` [exit=1.0000] si DeathExplode(1:0)
  - `Waffle_Explode_Death` -> `Off` [exit=1.0000] si (sin condicion)
