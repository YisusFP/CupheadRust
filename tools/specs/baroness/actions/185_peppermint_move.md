# Accion 185: `BaronessLevelPeppermint.move_cr`

- **Archivo C#:** `BaronessLevelPeppermint.cs` (linea 56, base `ParrySwitch`)
- **Metodos incluidos:** `move_cr`

## Codigo C# exacto
```csharp
	private IEnumerator move_cr()
	{
		float offsetX = 220f;
		Vector3 pos = base.transform.position;
		while (true)
		{
			if (base.transform.position.x > -640f - offsetX)
			{
				pos.x = Mathf.MoveTowards(base.transform.position.x, -640f - offsetX, speed * CupheadTime.FixedDelta);
			}
			else
			{
				Die();
			}
			base.transform.position = pos;
			yield return new WaitForFixedUpdate();
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_blue_jawbreaker`
- **Estado `Loop_Move`** -> clip `anim_level_baroness_blue_jawbreaker_loop` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 6 cuadros: jawbreak_sm_blue_0001, jawbreak_sm_blue_0002, jawbreak_sm_blue_0003, jawbreak_sm_blue_0001, jawbreak_sm_blue_0002, jawbreak_sm_blue_0003
