# Accion 119: `BaronessLevelGumball.move_cr`

- **Archivo C#:** `BaronessLevelGumball.cs` (linea 157, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `move_cr`
- **AudioManager:** `level_baroness_gumball_feet_loop`
- **Parametros/Clips referenciados en C#:** `Run_Legs`, `Turn`

## Codigo C# exacto
```csharp
	private IEnumerator move_cr()
	{
		YieldInstruction wait = new WaitForFixedUpdate();
		bool endedLoop = false;
		bool movingRight = false;
		float time = properties.gumballMovementSpeed;
		float end = 0f;
		float t = 0f;
		while (true)
		{
			float start = base.transform.position.x;
			end = ((!movingRight) ? (-640f + properties.offsetX.min) : (640f - properties.offsetX.max));
			while (t < time)
			{
				float val = t / time;
				base.transform.SetPosition(EaseUtils.Ease(EaseUtils.EaseType.easeInOutSine, start, end, val));
				if (val > 0.8f && !endedLoop)
				{
					if (isDying && !movingRight)
					{
						break;
					}
					if (state == State.On)
					{
						headSpark.SetActive(false);
					}
					base.animator.SetBool("Turn", true);
					base.animator.Play("Run_Legs");
					endedLoop = true;
				}
				t += CupheadTime.FixedDelta;
				yield return wait;
			}
			if (isDying)
			{
				break;
			}
			endedLoop = false;
			t = 0f;
			base.transform.SetPosition(end);
			movingRight = !movingRight;
			yield return wait;
		}
		while (base.transform.position.x > -940f)
		{
			base.transform.AddPosition((0f - properties.gumballDeathSpeed) * CupheadTime.FixedDelta);
			yield return wait;
		}
		AudioManager.Stop("level_baroness_gumball_feet_loop");
		Die();
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_blue_jawbreaker`
- **Estado `Loop_Move`** -> clip `anim_level_baroness_blue_jawbreaker_loop` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 6 cuadros: jawbreak_sm_blue_0001, jawbreak_sm_blue_0002, jawbreak_sm_blue_0003, jawbreak_sm_blue_0001, jawbreak_sm_blue_0002, jawbreak_sm_blue_0003
- **Estado `Turn`** -> clip `anim_level_baroness_blue_jawbreaker_turn` (0.4167s, loop=True, fps=12, speed=1)
  - Eventos: 0.2500s `Turn`
  - Sprites: 9 cuadros: jawbreak_sm_blue_turn_0001 .. jawbreak_sm_blue_turn_0001
- **Transiciones:**
  - `Loop_Move` -> `Turn` [inmediata] si Turn(1:0)
  - `Turn` -> `Loop_Move` [exit=1.0000] si (sin condicion)

### Controller `animator_level_baroness_waffle`
- **Estado `Waffle_Turn`** -> clip `anim_level_baroness_waffle_turn` (0.4167s, loop=False, fps=24, speed=1)
  - Eventos: 0.1667s `SoundWaffleWingflap`, 0.3750s `Turn`
  - Sprites: 20 cuadros: waffle_turn_0001 .. waffle_flap_0005
- **Estado `Waffle_Flap`** -> clip `anim_level_baroness_waffle_flap` (0.0417s, loop=True, fps=24, speed=1)
  - Sprites: 1 cuadros: waffle_flap_0005
- **Estado `Waffle_Flap_End`** -> clip `anim_level_baroness_waffle_flap_end` (0.1667s, loop=True, fps=24, speed=1)
  - Sprites: 8 cuadros: waffle_flap_0006 .. waffle_flap_0009
- **Transiciones:**
  - `Waffle_Turn` -> `Waffle_Flap` [exit=1.0000] si (sin condicion)
  - `Waffle_Flap` -> `Waffle_Flap_End` [exit=1.0000] si Turn(2:0)
  - `Waffle_Flap` -> `Waffle_Turn` [inmediata] si Turn(1:0)
