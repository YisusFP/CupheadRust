# Accion 160: `BaronessLevelJawbreakerMini.blink_cr`

- **Archivo C#:** `BaronessLevelJawbreakerMini.cs` (linea 214, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `blink_cr`
- **Parametros/Clips referenciados en C#:** `Blink`

## Codigo C# exacto
```csharp
	private IEnumerator blink_cr()
	{
		while (state == State.Spawned)
		{
			base.animator.SetTrigger("Blink");
			int timeBetweenNext = Random.Range(2, 4);
			yield return CupheadTime.WaitForSeconds(this, timeBetweenNext);
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_blue_jawbreaker`
- **Estado `Loop_Move`** -> clip `anim_level_baroness_blue_jawbreaker_loop` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 6 cuadros: jawbreak_sm_blue_0001, jawbreak_sm_blue_0002, jawbreak_sm_blue_0003, jawbreak_sm_blue_0001, jawbreak_sm_blue_0002, jawbreak_sm_blue_0003
- **Estado `Blink`** -> clip `anim_level_baroness_blue_jawbreaker_blink` (0.3750s, loop=True, fps=24, speed=1)
  - Sprites: 12 cuadros: jawbreak_sm_blue_0004 .. jawbreak_sm_blue_0005
- **Transiciones:**
  - `Blink` -> `Loop_Move` [exit=0.3333] si (sin condicion)
