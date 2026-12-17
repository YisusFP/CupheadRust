# Accion 60: `BaronessLevelCastle.shoot_cr`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 440, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `shoot_cr`
- **AudioManager:** `level_baroness_stick_head_closed`, `level_baroness_stick_head_open`
- **Parametros/Clips referenciados en C#:** `Baroness_Pop_Up`, `Castle_Close`, `Leave`, `ToShoot`, `level_baroness_stick_head_closed`, `level_baroness_stick_head_open`

## Codigo C# exacto
```csharp
	private IEnumerator shoot_cr()
	{
		state = State.Idle;
		LevelProperties.Baroness.BaronessVonBonbon p = base.properties.CurrentState.baronessVonBonbon;
		string[] pattern = p.timeString.GetRandom().Split(',');
		timeIndex = UnityEngine.Random.Range(0, pattern.Length);
		Collider2D collider = baronessPhase1.shootPoint.GetComponent<Collider2D>();
		while (true)
		{
			float timeShoot;
			Parser.FloatTryParse(pattern[timeIndex], out timeShoot);
			yield return CupheadTime.WaitForSeconds(this, timeShoot);
			baronessPhase1.shotEnough = false;
			if (castleOpen)
			{
				yield return base.animator.WaitForAnimationToEnd(this, "Castle_Close");
			}
			baronessPoppedUp = true;
			AudioManager.Play("level_baroness_stick_head_open");
			baronessPhase1.animator.Play("Baroness_Pop_Up");
			while (baronessPoppedUp)
			{
				collider.enabled = true;
				if ((float)baronessPhase1.shootCounter < p.attackCount.RandomFloat() && !baronessPhase1.shotEnough)
				{
					baronessPhase1.animator.SetTrigger("ToShoot");
					yield return CupheadTime.WaitForSeconds(this, p.attackDelay);
					yield return null;
					continue;
				}
				break;
			}
			baronessPoppedUp = false;
			collider.enabled = false;
			baronessPhase1.shootCounter = 0;
			AudioManager.Play("level_baroness_stick_head_closed");
			baronessPhase1.animator.SetTrigger("Leave");
			if (timeIndex < pattern.Length - 1)
			{
				timeIndex++;
			}
			else
			{
				timeIndex = 0;
			}
			yield return null;
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_castle`
- **Estado `Idle`** -> clip `anim_level_baroness_castle_idle` (0.8750s, loop=True, fps=24, speed=1)
  - Eventos: 0.0000s `Blink`, 0.5417s `HitCastleFrame`
  - Sprites: 164 cuadros: baroness_castle_idle_0001 .. baroness_castle_idle_blink_0007
- **Estado `Castle_Open_Loop`** -> clip `anim_level_baroness_castle_open_loop` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 24 cuadros: baroness_castle_open_loop_0001 .. baroness_castle_open_loop_bottom_0003
- **Estado `Castle_Close`** -> clip `anim_level_baroness_castle_close` (0.4167s, loop=True, fps=24, speed=1)
  - Sprites: 40 cuadros: baroness_castle_open_0010 .. baroness_castle_open_black_0001
- **Transiciones:**
  - `Castle_Open_Loop` -> `Castle_Close` [inmediata] si ToCastleLoop(2:0)
  - `Castle_Close` -> `Idle` [exit=1.0000] si (sin condicion)

### Controller `animator_level_baroness_the_baroness`
- **Estado `Baroness_Pop_Up`** -> clip `anim_level_baroness_baroness_pop_up` (0.7500s, loop=False, fps=24, speed=1)
  - Eventos: 0.0417s `SoundVoiceEffort`
  - Sprites: 30 cuadros: baroness_shoot_0001 .. baroness_shoot_0015
- **Estado `Baroness_Idle`** -> clip `anim_level_baroness_baroness_idle` (0.3333s, loop=True, fps=12, speed=1)
  - Sprites: 8 cuadros: baroness_shoot_0016 .. baroness_shoot_0017
- **Estado `Baroness_Shoot`** -> clip `anim_level_baroness_baroness_shoot` (0.4167s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `ShootCounter`
  - Sprites: 20 cuadros: baroness_shoot_0019 .. baroness_shoot_0028
- **Estado `Baroness_Leave`** -> clip `anim_level_baroness_baroness_leave` (0.4167s, loop=False, fps=24, speed=1)
  - Sprites: 20 cuadros: baroness_shoot_0029 .. baroness_shoot_0038
- **Transiciones:**
  - `Baroness_Pop_Up` -> `Baroness_Idle` [exit=1.0000] si (sin condicion)
  - `Baroness_Idle` -> `Baroness_Shoot` [exit=1.0000] si ToShoot(1:0)
  - `Baroness_Idle` -> `Baroness_Leave` [exit=0.0000] si Leave(1:0)
  - `Baroness_Shoot` -> `Baroness_Leave` [exit=0.0000] si Leave(1:0)
  - `Baroness_Shoot` -> `Baroness_Idle` [exit=1.0000] si (sin condicion)
