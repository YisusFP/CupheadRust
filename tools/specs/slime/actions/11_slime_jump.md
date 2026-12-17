# Accion 11: `SlimeLevelSlime.jump_cr`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 198, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `jump_cr`
- **Parametros/Clips referenciados en C#:** `Apex`, `Continue`, `Jump`, `Jump_Squish_Loop`, `Land`, `LandingDeath`, `Transform`, `Up`

## Codigo C# exacto
```csharp
	private IEnumerator jump_cr()
	{
		LevelProperties.Slime.Jump p = CurrentPropertyState.jump;
		string[] pattern = p.patternString.Split(',');
		int i = Random.Range(0, pattern.Length);
		int numJumpsLeft = 0;
		if (firstTime && isBig)
		{
			numJumpsLeft = p.bigSlimeInitialJumpPunchCount;
			firstTime = false;
		}
		else
		{
			numJumpsLeft = p.numJumps.RandomInt();
		}
		base.animator.SetTrigger("Jump");
		float delay = p.groundDelay;
		playerToPunch = PlayerManager.GetNext();
		while (true)
		{
			if (pattern[i][0] == 'D')
			{
				Parser.FloatTryParse(pattern[i].Substring(1), out delay);
			}
			else
			{
				yield return base.animator.WaitForAnimationToStart(this, "Jump_Squish_Loop");
				if (isBig)
				{
					BigJumpAudio();
				}
				else
				{
					SmallJumpAudio();
				}
				yield return CupheadTime.WaitForSeconds(this, delay);
				base.animator.SetTrigger("Continue");
				yield return base.animator.WaitForAnimationToStart(this, "Up");
				bool goingUp = true;
				bool highJump = pattern[i][0] == 'H';
				if (pattern[i][0] == 'R')
				{
					highJump = Rand.Bool();
				}
				velocityY = ((!highJump) ? p.lowJumpVerticalSpeed : p.highJumpVerticalSpeed);
				float speedX = ((!highJump) ? p.lowJumpHorizontalSpeed : p.highJumpHorizontalSpeed);
				gravity = ((!highJump) ? p.lowJumpGravity : p.highJumpGravity);
				inAir = true;
				Direction moveDir = facingDirection;
				shadow.enabled = true;
				while (goingUp || base.transform.position.y > onGroundY)
				{
					velocityY -= gravity * CupheadTime.FixedDelta * hitPauseCoefficient();
					float velocityX = ((moveDir != Direction.Left) ? speedX : (0f - speedX));
					base.transform.AddPosition(velocityX * CupheadTime.FixedDelta * hitPauseCoefficient(), velocityY * CupheadTime.FixedDelta * hitPauseCoefficient());
					if (velocityY < 0f && goingUp)
					{
						goingUp = false;
						base.animator.SetTrigger("Apex");
					}
					if ((moveDir == Direction.Left && base.transform.position.x < 0f - maxX) || (moveDir == Direction.Right && base.transform.position.x > maxX))
					{
						if (moveDir == Direction.Left)
						{
							base.transform.SetPosition(0f - maxX);
							moveDir = Direction.Right;
						}
						else
						{
							base.transform.SetPosition(maxX);
							moveDir = Direction.Left;
						}
						if (!goingUp)
						{
							speedX = 0f;
						}
						Turn();
					}
					yield return new WaitForFixedUpdate();
				}
				base.transform.SetPosition(null, onGroundY);
				shadow.enabled = false;
				inAir = false;
				delay = p.groundDelay;
				float screenShakeCoefficient = ((!highJump) ? 1f : 1.5f);
				screenShakeCoefficient *= ((!isBig) ? 1f : 2f);
				CupheadLevelCamera.Current.Shake(5f * screenShakeCoefficient, 0.2f * screenShakeCoefficient);
				dustPrefab.Create(base.transform.position);
				if (wantsToTransform && base.transform.position.x > -350f && base.transform.position.x < 350f)
				{
					base.animator.SetTrigger("Transform");
					yield break;
				}
				if (dieOnLand)
				{
					base.animator.SetTrigger("LandingDeath");
					state = State.Dying;
					yield break;
				}
				base.animator.SetTrigger("Land");
				if (isBig && !firstPunch)
				{
					jumpsBeforeFirstPunch--;
					if (jumpsBeforeFirstPunch == 0)
					{
						firstPunch = true;
						yield return Punch();
						yield break;
					}
				}
				else
				{
					numJumpsLeft--;
					if (numJumpsLeft <= 0 && inPunchPosition())
					{
						break;
					}
				}
			}
			i = (i + 1) % pattern.Length;
		}
		yield return Punch();
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_slime_big_slime`
- **Estado `Init`** -> clip `None` (speed=1)
- **Estado `Jump_Squish_Loop`** -> clip `anim_level_slime_big_slime_jump_squish_loop` (0.0833s, loop=True, fps=24, speed=1)
  - Sprites: 4 cuadros: lg_slime_jump_0004, lg_slime_jump_0005, lg_slime_jump_0004, lg_slime_jump_0005
- **Estado `Down`** -> clip `anim_level_slime_big_slime_jump_down` (0.2083s, loop=True, fps=24, speed=1)
  - Sprites: 10 cuadros: lg_slime_air_down_0001 .. lg_slime_air_down_0005
- **Estado `Up`** -> clip `anim_level_slime_big_slime_jump_up` (0.1667s, loop=True, fps=24, speed=1)
  - Sprites: 8 cuadros: lg_slime_air_up_0001 .. lg_slime_air_up_0004
- **Estado `Apex`** -> clip `anim_level_slime_big_slime_jump_apex` (0.2083s, loop=False, fps=24, speed=1)
  - Sprites: 10 cuadros: lg_slime_up_down_trans_0001 .. lg_slime_up_down_trans_0005
- **Estado `Up_Turn`** -> clip `anim_level_slime_big_slime_jump_up_turn` (0.1250s, loop=False, fps=24, speed=1)
  - Sprites: 6 cuadros: lg_slime_air_up_turn_0001, lg_slime_air_up_turn_0002, lg_slime_air_up_turn_0003, lg_slime_air_up_turn_0001, lg_slime_air_up_turn_0002, lg_slime_air_up_turn_0003
- **Estado `Jump_Squish_Start`** -> clip `anim_level_slime_big_slime_jump_squish_start` (0.1250s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `BigLandAudio` -> sfx=['slime_big_land']
  - Sprites: 6 cuadros: lg_slime_jump_0001, lg_slime_jump_0002, lg_slime_jump_0003, lg_slime_jump_0001, lg_slime_jump_0002, lg_slime_jump_0003
- **Estado `Jump_Squish_End`** -> clip `anim_level_slime_big_slime_jump_squish_end` (0.1250s, loop=False, fps=24, speed=1)
  - Sprites: 6 cuadros: lg_slime_jump_0006, lg_slime_jump_0007, lg_slime_jump_0008, lg_slime_jump_0006, lg_slime_jump_0007, lg_slime_jump_0008
- **Estado `Punch_Start`** -> clip `anim_level_slime_big_slime_punch_start` (0.2500s, loop=False, fps=24, speed=1)
  - Eventos: 0.1250s `BigPunchAudio` -> sfx=['slime_big_punch', 'slime_big_punch_voice']
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0417s:0.0 -> 0.0833s:130.0 -> 0.2083s:220.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0417s:130.0 -> 0.0833s:170.0 -> 0.2083s:190.0
  - Sprites: 12 cuadros: lg_slime_jump_0007 .. lg_slime_punch_0008
- **Estado `Punch_Start_Turn`** -> clip `anim_level_slime_big_slime_punch_start_turn` (0.3333s, loop=False, fps=24, speed=1)
  - Eventos: 0.1250s `BigPunchAudio` -> sfx=['slime_big_punch', 'slime_big_punch_voice'], 0.2917s `PunchTurn`
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0833s:-130.0 -> 0.2500s:-220.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0833s:170.0 -> 0.2500s:190.0
  - Sprites: 16 cuadros: lg_slime_turn_punch_0001 .. lg_slime_punch_0009
- **Estado `Punch_End`** -> clip `anim_level_slime_big_slime_punch_end` (0.4583s, loop=False, fps=24, speed=1)
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:-500.0 -> 0.0417s:-270.0 -> 0.0833s:100.0 -> 0.1250s:180.0 -> 0.2500s:240.0 -> 0.4167s:0.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:180.0 -> 0.0417s:180.0 -> 0.0833s:200.0 -> 0.1250s:190.0 -> 0.4167s:130.0
  - Collider `<root>` `cid=58:m_Radius`: 0.0000s:110.0 -> 0.0833s:80.0
  - Sprites: 22 cuadros: lg_slime_punch_0015 .. lg_slime_punch_0005
- **Estado `Punch_Blink_Start`** -> clip `anim_level_slime_big_slime_punch_blink_start` (1.0833s, loop=False, fps=24, speed=1)
  - Eventos: 0.2083s `BlinkAudio` -> sfx=['slime_blink'], 0.4583s `BlinkAudio` -> sfx=['slime_blink'], 0.7083s `BlinkAudio` -> sfx=['slime_blink'], 0.9167s `BigPunchAudio` -> sfx=['slime_big_punch', 'slime_big_punch_voice'], 1.0417s `BigPunchAudio` -> sfx=['slime_big_punch', 'slime_big_punch_voice']
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:0.0 -> 0.7917s:0.0 -> 0.8333s:0.0 -> 1.0417s:220.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:130.0 -> 0.7917s:130.0 -> 0.8333s:130.0 -> 1.0417s:190.0
  - Sprites: 38 cuadros: lg_slime_jump_0007 .. lg_slime_punch_0008
- **Estado `Punch_Blink_Start_Turn`** -> clip `anim_level_slime_big_slime_punch_blink_start_turn` (1.2500s, loop=False, fps=24, speed=1)
  - Eventos: 0.2500s `PunchTurn`, 1.0833s `BigPunchAudio` -> sfx=['slime_big_punch', 'slime_big_punch_voice']
  - Collider `Shadow` `cid=212:m_Enabled`: 0.1250s:1.0 -> 0.2500s:0.0
  - Collider `<root>` `cid=58:m_Offset.x`: 0.1250s:0.0 -> 0.8750s:0.0 -> 0.9167s:0.0 -> 1.2083s:220.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.1250s:130.0 -> 1.2083s:190.0
  - Sprites: 48 cuadros: lg_slime_jump_0006 .. lg_slime_punch_0008
- **Transiciones:**
  - `Init` -> `Jump_Squish_Start` [inmediata] si Jump(1:0)
  - `Jump_Squish_Loop` -> `Jump_Squish_End` [exit=0.0000] si Continue(1:0)
  - `Jump_Squish_Loop` -> `Punch_Blink_Start_Turn` [exit=0.0000] si StartPunchTurn(1:0) && FirstPunch(1:0)
  - `Jump_Squish_Loop` -> `Punch_Blink_Start` [exit=0.0000] si StartPunch(1:0) && FirstPunch(1:0)
  - `Jump_Squish_Loop` -> `Punch_Start` [exit=0.0000] si StartPunch(1:0) && FirstPunch(2:0)
  - `Jump_Squish_Loop` -> `Punch_Start_Turn` [exit=0.0000] si StartPunchTurn(1:0) && FirstPunch(2:0)
  - `Up` -> `Up_Turn` [inmediata] si Turn(1:0)
  - `Up` -> `Apex` [inmediata] si Apex(1:0)
  - `Apex` -> `Down` [exit=0.0000] si (sin condicion)
  - `Up_Turn` -> `Up` [exit=0.0000] si (sin condicion)
  - `Jump_Squish_Start` -> `Jump_Squish_Loop` [exit=0.0000] si (sin condicion)
  - `Jump_Squish_End` -> `Up` [exit=0.0000] si (sin condicion)
  - `Punch_End` -> `Jump_Squish_Start` [exit=0.0000] si Jump(1:0)

### Controller `animator_level_slime_small_slime`
- **Estado `Intro_Loop`** -> clip `anim_level_slime_small_slime_intro_loop` (0.4167s, loop=True, fps=24, speed=1)
  - Sprites: 12 cuadros: slime_intro_0001 .. slime_intro_0002
- **Estado `Jump_Squish_Loop`** -> clip `anim_level_slime_small_slime_jump_squish_loop` (0.0833s, loop=True, fps=24, speed=1)
  - Sprites: 4 cuadros: slime_jump_0004, slime_jump_0005, slime_jump_0004, slime_jump_0005
- **Estado `Down`** -> clip `anim_level_slime_small_slime_jump_down` (0.1250s, loop=True, fps=24, speed=1)
  - Sprites: 6 cuadros: slime_air_down_0001, slime_air_down_0002, slime_air_down_0003, slime_air_down_0001, slime_air_down_0002, slime_air_down_0003
- **Estado `Up`** -> clip `anim_level_slime_small_slime_jump_up` (0.1250s, loop=True, fps=24, speed=1)
  - Sprites: 6 cuadros: slime_air_up_0001, slime_air_up_0002, slime_air_up_0003, slime_air_up_0001, slime_air_up_0002, slime_air_up_0003
- **Estado `Apex`** -> clip `anim_level_slime_small_slime_jump_apex` (0.2083s, loop=False, fps=24, speed=1)
  - Sprites: 10 cuadros: slime_up_down_trans_0001 .. slime_up_down_trans_0005
- **Estado `Up_Turn`** -> clip `anim_level_slime_small_slime_jump_up_turn` (0.1250s, loop=False, fps=24, speed=1)
  - Sprites: 6 cuadros: slime_air_up_turn_0001, slime_air_up_turn_0002, slime_air_up_turn_0003, slime_air_up_turn_0001, slime_air_up_turn_0002, slime_air_up_turn_0003
- **Estado `Jump_Squish_Start`** -> clip `anim_level_slime_small_slime_jump_squish_start` (0.1250s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `SmallLandAudio` -> sfx=['slime_small_land']
  - Sprites: 6 cuadros: slime_jump_0001, slime_jump_0002, slime_jump_0003, slime_jump_0001, slime_jump_0002, slime_jump_0003
- **Estado `Jump_Squish_End`** -> clip `anim_level_slime_small_slime_jump_squish_end` (0.1667s, loop=False, fps=24, speed=1)
  - Sprites: 8 cuadros: slime_jump_0006 .. slime_jump_0009
- **Estado `Transform`** -> clip `anim_level_slime_small_slime_transform` (7.5000s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `SmallTransformAudio` -> sfx=['slime_small_transform'], 2.5000s `QuestionMarksOn`, 6.1667s `QuestionMarksOff`, 6.5000s `TurnBig`
  - Collider `<root>` `cid=58:m_Radius`: 0.0000s:80.0 -> 4.2083s:80.0 -> 4.2917s:80.0 -> 4.8333s:160.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:75.0 -> 4.2083s:75.0 -> 4.2917s:75.0 -> 4.8333s:130.0
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:0.0 -> 7.4583s:0.0
  - Collider `SpikerParent` `localPosition`: 0.0000s:(0,70) -> 2.5000s:(-156.2,197) -> 3.4167s:(-156.2,197) -> 4.2917s:(-156.2,197) -> 4.8333s:(-209,226.4) -> 6.1667s:(-209,226.4)
  - Collider `SpikerParent (1)` `localPosition`: 0.0000s:(0,70) -> 2.5000s:(0,313) -> 3.4167s:(0,313) -> 4.2917s:(0,313) -> 4.4167s:(0,430.1) -> 4.6250s:(0,484.7) -> 4.8333s:(0,403.02) -> 6.1667s:(0,403.02)
  - Collider `SpikerParent (2)` `localPosition`: 0.0000s:(0,70) -> 2.5000s:(156.2,197) -> 3.4167s:(156.2,197) -> 4.2917s:(156.2,197) -> 4.8333s:(209,226.4) -> 6.1667s:(209,226.4)
  - Sprites: 226 cuadros: slime_jump_0001 .. lg_slime_idle_0002
- **Estado `Punch_End`** -> clip `anim_level_slime_small_slime_punch_end` (0.2083s, loop=False, fps=24, speed=1)
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:190.0 -> 0.0417s:170.0 -> 0.0833s:120.0 -> 0.1250s:100.0 -> 0.1667s:80.0
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:-150.0 -> 0.0417s:-80.0 -> 0.0833s:-25.0 -> 0.1250s:-10.0 -> 0.1667s:0.0
  - Collider `<root>` `cid=58:m_Radius`: 0.0000s:140.0 -> 0.0417s:120.0 -> 0.0833s:100.0 -> 0.1250s:90.0 -> 0.1667s:80.0
  - Collider `ArmCollider` `cid=61:m_Offset.y`: 0.0000s:72.38287 -> 0.1667s:72.38287
  - Collider `ArmCollider` `cid=61:m_Size.y`: 0.0000s:145.76575 -> 0.1667s:145.76575
  - Collider `ArmCollider` `cid=61:m_Offset.x`: 0.0000s:2.4128113 -> 0.1667s:2.4128113
  - Collider `ArmCollider` `cid=61:m_Size.x`: 0.0000s:44.430054 -> 0.1667s:44.430054
  - Sprites: 10 cuadros: slime_punch_0012 .. slime_punch_0016
- **Transiciones:**
  - `Intro_Loop` -> `Jump_Squish_Start` [exit=0.0000] si Jump(1:0)
  - `Jump_Squish_Loop` -> `Jump_Squish_End` [exit=0.0000] si Continue(1:0)
  - `Up` -> `Up_Turn` [inmediata] si Turn(1:0)
  - `Up` -> `Apex` [inmediata] si Apex(1:0)
  - `Apex` -> `Down` [exit=0.0000] si (sin condicion)
  - `Up_Turn` -> `Up` [exit=0.0000] si (sin condicion)
  - `Jump_Squish_Start` -> `Jump_Squish_Loop` [exit=0.0000] si (sin condicion)
  - `Jump_Squish_End` -> `Up` [exit=0.0000] si (sin condicion)
  - `Punch_End` -> `Jump_Squish_Start` [exit=0.0000] si Jump(1:0)

### Controller `animator_level_slime_tombstone`
- **Estado `Fall`** -> clip `None` (speed=1)
- **Estado `Land`** -> clip `anim_level_slime_tombstone_land` (1.9167s, loop=False, fps=24, speed=1)
  - Sprites: 92 cuadros: slime_tomb_slam_0003 .. slime_tomb_trans_0004
- **Estado `Move_Left_Start`** -> clip `anim_level_slime_tombstone_move_left_start` (0.1250s, loop=False, fps=24, speed=1)
  - Sprites: 6 cuadros: slime_tomb_lt_trans_0001, slime_tomb_lt_trans_0002, slime_tomb_lt_trans_0003, slime_tomb_lt_trans_0001, slime_tomb_lt_trans_0002, slime_tomb_lt_trans_0003
- **Estado `Move_Right_Start`** -> clip `anim_level_slime_tombstone_move_right_start` (0.1250s, loop=False, fps=24, speed=1)
  - Sprites: 6 cuadros: slime_tomb_rt_trans_0001, slime_tomb_rt_trans_0002, slime_tomb_rt_trans_0003, slime_tomb_rt_trans_0001, slime_tomb_rt_trans_0002, slime_tomb_rt_trans_0003
- **Transiciones:**
  - `Fall` -> `Land` [inmediata] si Continue(1:0)
  - `Land` -> `Move_Left_Start` [exit=0.0000] si MoveLeft(1:0)
  - `Land` -> `Move_Right_Start` [exit=0.0000] si MoveRight(1:0)
