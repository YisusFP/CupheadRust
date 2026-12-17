# Accion 191: `BaronessLevelPlatform.move_cr`

- **Archivo C#:** `BaronessLevelPlatform.cs` (linea 27, base `PlatformingLevelPlatformSag`)
- **Metodos incluidos:** `move_cr`
- **Parametros/Clips referenciados en C#:** `Fast`, `Slow`

## Codigo C# exacto
```csharp
	private IEnumerator move_cr()
	{
		bool movingLeft = true;
		while (true)
		{
			Vector3 pos = base.transform.position;
			if (movingLeft)
			{
				if (castle.state == BaronessLevelCastle.State.Chase)
				{
					base.animator.Play("Fast");
				}
				pos.x = Mathf.MoveTowards(base.transform.position.x, -640f + properties.LeftBoundaryOffset, speed * (float)CupheadTime.Delta);
				movingLeft = ((base.transform.position.x != -640f + properties.LeftBoundaryOffset) ? true : false);
			}
			else
			{
				if (castle.state == BaronessLevelCastle.State.Chase)
				{
					base.animator.Play("Slow");
				}
				pos.x = Mathf.MoveTowards(base.transform.position.x, (float)Level.Current.Right - properties.RightBoundaryOffset, speed * (float)CupheadTime.Delta);
				movingLeft = ((base.transform.position.x == (float)Level.Current.Right - properties.RightBoundaryOffset) ? true : false);
			}
			base.transform.position = pos;
			yield return null;
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_blue_jawbreaker`
- **Estado `Loop_Move`** -> clip `anim_level_baroness_blue_jawbreaker_loop` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 6 cuadros: jawbreak_sm_blue_0001, jawbreak_sm_blue_0002, jawbreak_sm_blue_0003, jawbreak_sm_blue_0001, jawbreak_sm_blue_0002, jawbreak_sm_blue_0003

### Controller `animator_level_baroness_platform`
- **Estado `Slow`** -> clip `anim_level_baroness_platform_slow` (0.2917s, loop=True, fps=24, speed=1)
  - Sprites: 28 cuadros: baroness_candy_platform_left_flappers_0001 .. baroness_candy_platform_right_flappers_0007
- **Estado `Fast`** -> clip `anim_level_baroness_platform_fast` (0.2083s, loop=True, fps=24, speed=1)
  - Eventos: 0.0000s `SweatCounter`
  - Sprites: 20 cuadros: baroness_candy_platform_left_flappers_fast_0002 .. baroness_candy_platform_right_flappers_fast_0005
