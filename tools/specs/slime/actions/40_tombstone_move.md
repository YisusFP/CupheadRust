# Accion 40: `SlimeLevelTombstone.move_cr`

- **Archivo C#:** `SlimeLevelTombstone.cs` (linea 172, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `move_cr`
- **AudioManager:** `slime_tombstone_slide`
- **Parametros/Clips referenciados en C#:** `Dirt`, `Dirt_Off`, `Dust_End`, `Dust_Start`, `Dust_Start_End`, `slime_tombstone_slide`

## Codigo C# exacto
```csharp
	private IEnumerator move_cr()
	{
		YieldInstruction wait = new WaitForFixedUpdate();
		direction = ((!MathUtils.RandomBool()) ? Direction.Right : Direction.Left);
		string[] offsets = base.properties.CurrentState.tombstone.attackOffsetString.Split(',');
		offsetIndex = (offsetIndex + 1) % offsets.Length;
		float offset = 0f;
		Parser.FloatTryParse(offsets[offsetIndex], out offset);
		bool justStarted = true;
		while (!wantsToSmash)
		{
			base.animator.SetTrigger((direction != Direction.Right) ? "MoveLeft" : "MoveRight");
			yield return base.animator.WaitForAnimationToStart(this, (direction != Direction.Right) ? "Move_Left" : "Move_Right");
			base.animator.Play("Dirt");
			if (justStarted)
			{
				base.animator.Play("Dust_Start");
			}
			else
			{
				base.animator.Play("Dust_Start_End");
			}
			AudioManager.Play("slime_tombstone_slide");
			emitAudioFromObject.Add("slime_tombstone_slide");
			float startX = base.transform.position.x;
			float endX = ((direction != Direction.Right) ? (-500f) : 500f);
			float moveTime = Mathf.Abs(startX - endX) / base.properties.CurrentState.tombstone.moveSpeed;
			yield return TweenPositionX(startX, endX, moveTime, EaseUtils.EaseType.easeInOutSine);
			direction = ((direction != Direction.Right) ? Direction.Right : Direction.Left);
			justStarted = false;
		}
		base.animator.SetTrigger((direction != Direction.Right) ? "MoveLeft" : "MoveRight");
		yield return base.animator.WaitForAnimationToStart(this, (direction != Direction.Right) ? "Move_Left" : "Move_Right");
		base.animator.Play("Dust_Start_End");
		AudioManager.Play("slime_tombstone_slide");
		emitAudioFromObject.Add("slime_tombstone_slide");
		AbstractPlayerController player = PlayerManager.GetNext();
		float startX2 = base.transform.position.x;
		float endX2 = ((direction != Direction.Right) ? (-500f) : 500f);
		float moveTime2 = Mathf.Abs(startX2 - endX2) / base.properties.CurrentState.tombstone.moveSpeed;
		float targetX = 0f;
		float t = 0f;
		bool centeredOnPlayer = false;
		while (!centeredOnPlayer && t < moveTime2)
		{
			yield return wait;
			t += CupheadTime.FixedDelta * hitPauseCoefficient();
			base.transform.SetPosition(EaseUtils.Ease(EaseUtils.EaseType.easeInOutSine, startX2, endX2, t / moveTime2));
			if (player == null || player.IsDead)
			{
				player = PlayerManager.GetNext();
			}
			targetX = player.center.x + offset;
			if ((direction == Direction.Right && base.transform.position.x > targetX) || (direction == Direction.Left && base.transform.position.x < targetX))
			{
				centeredOnPlayer = true;
			}
		}
		base.transform.SetPosition(Mathf.Clamp(targetX, -500f, 500f));
		base.animator.Play("Dust_End");
		base.animator.Play("Dirt_Off");
		StartSmash();
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_slime_tombstone`
- **Estado `Move_Left_Start`** -> clip `anim_level_slime_tombstone_move_left_start` (0.1250s, loop=False, fps=24, speed=1)
  - Sprites: 6 cuadros: slime_tomb_lt_trans_0001, slime_tomb_lt_trans_0002, slime_tomb_lt_trans_0003, slime_tomb_lt_trans_0001, slime_tomb_lt_trans_0002, slime_tomb_lt_trans_0003
- **Estado `Move_Right_Start`** -> clip `anim_level_slime_tombstone_move_right_start` (0.1250s, loop=False, fps=24, speed=1)
  - Sprites: 6 cuadros: slime_tomb_rt_trans_0001, slime_tomb_rt_trans_0002, slime_tomb_rt_trans_0003, slime_tomb_rt_trans_0001, slime_tomb_rt_trans_0002, slime_tomb_rt_trans_0003
- **Estado `Move_Left`** -> clip `anim_level_slime_tombstone_move_left` (0.2500s, loop=True, fps=24, speed=1)
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:-40.0 -> 0.2083s:-40.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:150.0 -> 0.2083s:150.0
  - Sprites: 12 cuadros: slime_tomb_lt_move_0001 .. slime_tomb_lt_move_0002
- **Estado `Move_Right`** -> clip `anim_level_slime_tombstone_move_right` (0.2500s, loop=True, fps=24, speed=1)
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:40.0 -> 0.2083s:40.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:140.0 -> 0.2083s:140.0
  - Sprites: 12 cuadros: slime_tomb_rt_move_0001 .. slime_tomb_rt_move_0002
- **Estado `Dust_Loop`** -> clip `anim_level_slime_tombstone_dust_loop` (0.1667s, loop=True, fps=24, speed=1)
  - Sprites: 8 cuadros: slime_tomb_groundfx_0001 .. slime_tomb_groundfx_0004
- **Estado `Dust_Start`** -> clip `anim_level_slime_tombstone_dust_start` (0.2500s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `DustDirection`, 0.0833s `TombstoneTauntsAudio` -> sfx=['slime_tombstone_taunts']
  - Sprites: 12 cuadros: slime_tomb_groundfx_intro_0001 .. slime_tomb_groundfx_intro_0006
- **Estado `Dust_End`** -> clip `anim_level_slime_tombstone_dust_end` (0.2083s, loop=False, fps=24, speed=1)
  - Sprites: 8 cuadros: slime_tomb_groundfx_intro_0005 .. slime_tomb_groundfx_intro_0001
- **Estado `Dust_Start_End`** -> clip `anim_level_slime_tombstone_dust_start_end` (0.2917s, loop=False, fps=24, speed=1)
  - Eventos: 0.2500s `DustDirection`
  - Sprites: 22 cuadros: slime_tomb_groundfx_intro_0005 .. slime_tomb_groundfx_intro_0006
- **Estado `Dirt_Off`** -> clip `None` (speed=1)
- **Estado `Dirt`** -> clip `anim_level_slime_tombstone_dirt` (0.5000s, loop=True, fps=24, speed=1)
  - Sprites: 24 cuadros: slime_tomb_groundfx_dirt_0001 .. slime_tomb_groundfx_dirt_0012
- **Transiciones:**
  - `Move_Left_Start` -> `Move_Left` [exit=0.0000] si (sin condicion)
  - `Move_Right_Start` -> `Move_Right` [exit=0.0000] si (sin condicion)
  - `Dust_Start` -> `Dust_Loop` [exit=1.0000] si (sin condicion)
  - `Dust_Start_End` -> `Dust_Loop` [exit=1.0000] si (sin condicion)
