# Accion 159: `BaronessLevelJawbreakerMini.dying_cr`

- **Archivo C#:** `BaronessLevelJawbreakerMini.cs` (linea 202, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `dying_cr`
- **Parametros/Clips referenciados en C#:** `Dead`, `Death_End`

## Codigo C# exacto
```csharp
	private IEnumerator dying_cr()
	{
		Collider2D collider = GetComponent<Collider2D>();
		collider.enabled = false;
		yield return CupheadTime.WaitForSeconds(this, 1f);
		base.animator.SetTrigger("Dead");
		yield return CupheadTime.WaitForSeconds(this, 0.5f);
		rotateDeath = true;
		yield return base.animator.WaitForAnimationToEnd(this, "Death_End");
		KillMini();
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_blue_jawbreaker`
- **Estado `Death`** -> clip `anim_level_baroness_blue_jawbreaker_death1` (0.2083s, loop=False, fps=24, speed=1)
  - Sprites: 1 cuadros: jawbreak_sm_blue_death_0001
- **Estado `Death_End`** -> clip `anim_level_baroness_blue_jawbreaker_death2` (0.4167s, loop=False, fps=12, speed=1)
  - Sprites: 10 cuadros: jawbreak_sm_blue_death_0002 .. jawbreak_sm_blue_death_0006
- **Estado `Dead`** -> clip `None` (speed=1)
- **Transiciones:**
  - `Death` -> `Death_End` [exit=0.0000] si (sin condicion)
  - `Death_End` -> `Dead` [exit=0.0000] si (sin condicion)
