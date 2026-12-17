# Accion 108: `BaronessLevelFollowingProjectile.move_cr`

- **Archivo C#:** `BaronessLevelFollowingProjectile.cs` (linea 67, base `AbstractProjectile`)
- **Metodos incluidos:** `move_cr`

## Codigo C# exacto
```csharp
	private IEnumerator move_cr()
	{
		YieldInstruction wait = new WaitForFixedUpdate();
		float count = 0f;
		while (true)
		{
			Vector2 start = base.transform.position;
			target = player.transform.position;
			float followTime = properties.finalProjectileMoveDuration;
			float t = 0f;
			while (t < followTime)
			{
				base.transform.position = Vector3.MoveTowards(base.transform.position, target, properties.finalProjectileSpeed * CupheadTime.FixedDelta);
				t += CupheadTime.FixedDelta;
				yield return wait;
			}
			player = PlayerManager.GetNext();
			count++;
			if (count > properties.finalProjectileRedirectCount)
			{
				break;
			}
			yield return CupheadTime.WaitForSeconds(this, properties.finalProjectileRedirectDelay);
		}
		if (player == null || player.IsDead)
		{
			player = PlayerManager.GetNext();
		}
		Vector3 dir = player.transform.position - base.transform.position;
		while (true)
		{
			base.transform.position += dir.normalized * properties.finalProjectileSpeed * CupheadTime.FixedDelta;
			yield return wait;
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_blue_jawbreaker`
- **Estado `Loop_Move`** -> clip `anim_level_baroness_blue_jawbreaker_loop` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 6 cuadros: jawbreak_sm_blue_0001, jawbreak_sm_blue_0002, jawbreak_sm_blue_0003, jawbreak_sm_blue_0001, jawbreak_sm_blue_0002, jawbreak_sm_blue_0003
