# Accion 169: `BaronessLevelJellybeans.move_cr`

- **Archivo C#:** `BaronessLevelJellybeans.cs` (linea 137, base `AbstractProjectile`)
- **Metodos incluidos:** `move_cr`

## Codigo C# exacto
```csharp
	private IEnumerator move_cr()
	{
		YieldInstruction wait = new WaitForFixedUpdate();
		state = State.Run;
		float offset = 200f;
		while (base.transform.position.x > -640f - offset)
		{
			if (state != State.Jump)
			{
				Vector3 pos = base.transform.position;
				pos.x += (0f - speed) * CupheadTime.FixedDelta * hitPauseCoefficient();
				base.transform.position = pos;
			}
			yield return wait;
		}
		Die();
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_blue_jawbreaker`
- **Estado `Loop_Move`** -> clip `anim_level_baroness_blue_jawbreaker_loop` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 6 cuadros: jawbreak_sm_blue_0001, jawbreak_sm_blue_0002, jawbreak_sm_blue_0003, jawbreak_sm_blue_0001, jawbreak_sm_blue_0002, jawbreak_sm_blue_0003
