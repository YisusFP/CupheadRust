# Accion 121: `BaronessLevelGumball.on_cr`

- **Archivo C#:** `BaronessLevelGumball.cs` (linea 220, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `on_cr`
- **AudioManager:** `level_baroness_gumball_shoot_loop`
- **Parametros/Clips referenciados en C#:** `Open`, `Run_Open_Trans`

## Codigo C# exacto
```csharp
	private IEnumerator on_cr()
	{
		float rateTime = 0f;
		float attackTime = 0f;
		float attackDuration = properties.gumballAttackDurationOnRange.RandomFloat();
		base.animator.SetBool("Open", true);
		yield return base.animator.WaitForAnimationToStart(this, "Run_Open_Trans");
		AudioManager.PlayLoop("level_baroness_gumball_shoot_loop");
		emitAudioFromObject.Add("level_baroness_gumball_shoot_loop");
		headSpark.SetActive(true);
		state = State.On;
		while (attackTime < attackDuration && !isDying)
		{
			attackTime += (float)CupheadTime.Delta;
			if (rateTime > properties.rateOfFire)
			{
				fireProjectiles();
				rateTime = 0f;
			}
			else
			{
				rateTime += (float)CupheadTime.Delta;
			}
			yield return null;
		}
		base.animator.SetBool("Open", false);
		yield return new WaitForEndOfFrame();
		StartCoroutine(gumball_off_timer_cr());
		yield return null;
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_castle`
- **Estado `Closed`** -> clip `None` (speed=1)
- **Estado `Castle_Teeth_Open`** -> clip `anim_level_baroness_castle_teeth_open` (0.2500s, loop=False, fps=24, speed=1)
  - Eventos: 0.2083s `HideTeeth`
  - Sprites: 10 cuadros: castle_teeth_open_0001 .. castle_teeth_open_0005
- **Estado `Castle_Teeth_Close`** -> clip `anim_level_baroness_castle_teeth_close` (0.2083s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `ShowTeeth`
  - Sprites: 10 cuadros: castle_teeth_close_0001 .. castle_teeth_close_0005
- **Estado `Teeth_Off_Open`** -> clip `None` (speed=1)
- **Transiciones:**
  - `Closed` -> `Castle_Teeth_Open` [inmediata] si TeethOpen(1:0)
  - `Castle_Teeth_Open` -> `Teeth_Off_Open` [exit=1.0000] si (sin condicion)
  - `Castle_Teeth_Close` -> `Closed` [exit=1.0000] si (sin condicion)
  - `Teeth_Off_Open` -> `Castle_Teeth_Close` [inmediata] si TeethOpen(2:0)
