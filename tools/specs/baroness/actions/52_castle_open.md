# Accion 52: `BaronessLevelCastle.open_cr`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 288, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `open_cr`
- **AudioManager:** `level_baroness_castle_gate_close`, `level_baroness_castle_gate_open`, `level_baroness_stick_head_pop`
- **Parametros/Clips referenciados en C#:** `Baroness_Leave`, `Baroness_Mad_Start`, `Castle_Close`, `Castle_Open`, `PopIn`, `ToCastleLoop`, `level_baroness_castle_gate_close`, `level_baroness_castle_gate_open`, `level_baroness_stick_head_pop`

## Codigo C# exacto
```csharp
	private IEnumerator open_cr()
	{
		LevelProperties.Baroness.Open p = base.properties.CurrentState.open;
		castleOpen = true;
		if (baronessPoppedUp)
		{
			baronessPoppedUp = false;
			yield return baronessPhase1.animator.WaitForAnimationToEnd(this, "Baroness_Leave");
		}
		if (bossIndex != 0)
		{
			AudioManager.Play("level_baroness_castle_gate_open");
			base.animator.Play("Castle_Open");
			yield return base.animator.WaitForAnimationToEnd(this, "Castle_Open");
			baronessPhase1.animator.Play("Baroness_Mad_Start");
			AudioManager.Play("level_baroness_stick_head_pop");
			while (baronessPhase1.popUpCounter < 4)
			{
				yield return null;
			}
			baronessPhase1.animator.SetTrigger("PopIn");
			AudioManager.Play("level_baroness_stick_head_pop");
			baronessPhase1.popUpCounter = 0;
			yield return CupheadTime.WaitForSeconds(this, 1.5f);
		}
		switch ((BossPossibility)Enum.Parse(typeof(BossPossibility), BaronessLevel.PICKED_BOSSES[bossIndex]))
		{
		case BossPossibility.Gumball:
			SpawnGumball();
			break;
		case BossPossibility.Waffle:
			SpawnWaffle();
			break;
		case BossPossibility.CandyCorn:
			SpawnCandyCorn();
			break;
		case BossPossibility.Cupcake:
			SpawnCupcake();
			break;
		case BossPossibility.Jawbreaker:
			SpawnJawbreaker();
			break;
		}
		yield return CupheadTime.WaitForSeconds(this, setWaitTime);
		base.animator.SetBool("ToCastleLoop", false);
		if (bossIndex < p.miniBossAmount)
		{
			bossIndex++;
		}
		if (base.properties.CurrentState.jellybeans.startingPoint == (float)bossIndex)
		{
			StartJellybeans();
		}
		if (bossIndex == p.miniBossAmount)
		{
			maxMiniBosses = true;
		}
		AudioManager.Play("level_baroness_castle_gate_close");
		yield return base.animator.WaitForAnimationToEnd(this, "Castle_Close");
		castleOpen = false;
		if (base.properties.CurrentState.baronessVonBonbon.miniBossStart == (float)bossIndex)
		{
			StartBaronessShoot();
		}
		state = State.Idle;
		yield return null;
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_castle`
- **Estado `Idle`** -> clip `anim_level_baroness_castle_idle` (0.8750s, loop=True, fps=24, speed=1)
  - Eventos: 0.0000s `Blink`, 0.5417s `HitCastleFrame`
  - Sprites: 164 cuadros: baroness_castle_idle_0001 .. baroness_castle_idle_blink_0007
- **Estado `Castle_Open`** -> clip `anim_level_baroness_castle_open` (0.4167s, loop=False, fps=24, speed=1)
  - Eventos: 0.3750s `SetEyes`
  - Sprites: 38 cuadros: baroness_castle_open_0001 .. baroness_castle_open_black_0009
- **Estado `Castle_Open_Loop`** -> clip `anim_level_baroness_castle_open_loop` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 24 cuadros: baroness_castle_open_loop_0001 .. baroness_castle_open_loop_bottom_0003
- **Estado `Castle_Close`** -> clip `anim_level_baroness_castle_close` (0.4167s, loop=True, fps=24, speed=1)
  - Sprites: 40 cuadros: baroness_castle_open_0010 .. baroness_castle_open_black_0001
- **Estado `Closed`** -> clip `None` (speed=1)
- **Estado `Castle_Open_Eyes_Loop 0`** -> clip `anim_level_baroness_castle_eyes_open_loop` (0.5000s, loop=True, fps=24, speed=1)
  - Sprites: 48 cuadros: baroness_castle_eyes_loop_0001 .. baroness_castle_eyes_loop_top_0012
- **Estado `Castle_Open_Eyes_Loop`** -> clip `anim_level_baroness_castle_eyes_open_loop` (0.5000s, loop=True, fps=24, speed=1)
  - Sprites: 48 cuadros: baroness_castle_eyes_loop_0001 .. baroness_castle_eyes_loop_top_0012
- **Estado `Castle_Teeth_Open`** -> clip `anim_level_baroness_castle_teeth_open` (0.2500s, loop=False, fps=24, speed=1)
  - Eventos: 0.2083s `HideTeeth`
  - Sprites: 10 cuadros: castle_teeth_open_0001 .. castle_teeth_open_0005
- **Estado `Teeth_Off_Open`** -> clip `None` (speed=1)
- **Transiciones:**
  - `Castle_Open` -> `Castle_Open_Loop` [exit=1.0000] si (sin condicion)
  - `Castle_Open_Loop` -> `Castle_Close` [inmediata] si ToCastleLoop(2:0)
  - `Castle_Close` -> `Idle` [exit=1.0000] si (sin condicion)
  - `Closed` -> `Castle_Open_Eyes_Loop` [inmediata] si ToCastleLoop(1:0)
  - `Closed` -> `Castle_Teeth_Open` [inmediata] si TeethOpen(1:0)
  - `Castle_Open_Eyes_Loop` -> `Closed` [inmediata] si ToCastleLoop(2:0)
  - `Castle_Teeth_Open` -> `Teeth_Off_Open` [exit=1.0000] si (sin condicion)

### Controller `animator_level_baroness_the_baroness`
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Baroness_Idle`** -> clip `anim_level_baroness_baroness_idle` (0.3333s, loop=True, fps=12, speed=1)
  - Sprites: 8 cuadros: baroness_shoot_0016 .. baroness_shoot_0017
- **Estado `Baroness_Shoot`** -> clip `anim_level_baroness_baroness_shoot` (0.4167s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `ShootCounter`
  - Sprites: 20 cuadros: baroness_shoot_0019 .. baroness_shoot_0028
- **Estado `Baroness_Leave`** -> clip `anim_level_baroness_baroness_leave` (0.4167s, loop=False, fps=24, speed=1)
  - Sprites: 20 cuadros: baroness_shoot_0029 .. baroness_shoot_0038
- **Estado `Baroness_Mad_Start`** -> clip `anim_level_baroness_baroness_mad_start` (0.5417s, loop=False, fps=24, speed=1)
  - Eventos: 0.3333s `SoundVoiceAngry`
  - Sprites: 20 cuadros: baroness_mad_0001 .. baroness_mad_0010
- **Estado `Baroness_Mad_Loop`** -> clip `anim_level_baroness_baroness_mad_loop` (0.3333s, loop=True, fps=24, speed=1)
  - Eventos: 0.2500s `PopUpCounter`
  - Sprites: 8 cuadros: baroness_mad_0011 .. baroness_mad_0012
- **Estado `Baroness_Mad_End`** -> clip `anim_level_baroness_baroness_mad_end` (0.5000s, loop=False, fps=24, speed=1)
  - Sprites: 24 cuadros: baroness_mad_0012 .. baroness_mad_0001
- **Estado `Off`** -> clip `None` (speed=1)
- **Transiciones:**
  - `Baroness_Idle` -> `Baroness_Shoot` [exit=1.0000] si ToShoot(1:0)
  - `Baroness_Idle` -> `Baroness_Leave` [exit=0.0000] si Leave(1:0)
  - `Baroness_Shoot` -> `Baroness_Leave` [exit=0.0000] si Leave(1:0)
  - `Baroness_Shoot` -> `Baroness_Idle` [exit=1.0000] si (sin condicion)
  - `Baroness_Leave` -> `Off` [exit=1.0000] si (sin condicion)
  - `Baroness_Mad_Start` -> `Baroness_Mad_Loop` [exit=1.0000] si (sin condicion)
  - `Baroness_Mad_Loop` -> `Baroness_Mad_End` [inmediata] si PopIn(1:0)
  - `Baroness_Mad_End` -> `Off` [exit=0.5385] si (sin condicion)
