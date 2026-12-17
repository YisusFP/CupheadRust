# Accion 154: `BaronessLevelJawbreakerMini.move_cr`

- **Archivo C#:** `BaronessLevelJawbreakerMini.cs` (linea 152, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `move_cr`

## Codigo C# exacto
```csharp
	private IEnumerator move_cr()
	{
		while (true)
		{
			pathLength = 0f;
			for (int i = 0; i < bigPath.Count - 1; i++)
			{
				pathLength += Vector3.Distance(bigPath[i], bigPath[i + 1]);
				if ((float)CupheadTime.Delta == 0f)
				{
					yield return null;
				}
			}
			yield return null;
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_blue_jawbreaker`
- **Estado `Loop_Move`** -> clip `anim_level_baroness_blue_jawbreaker_loop` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 6 cuadros: jawbreak_sm_blue_0001, jawbreak_sm_blue_0002, jawbreak_sm_blue_0003, jawbreak_sm_blue_0001, jawbreak_sm_blue_0002, jawbreak_sm_blue_0003
