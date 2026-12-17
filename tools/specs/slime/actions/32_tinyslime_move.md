# Accion 32: `SlimeLevelTinySlime.move_cr`

- **Archivo C#:** `SlimeLevelTinySlime.cs` (linea 102, base `AbstractCollidableObject`)
- **Metodos incluidos:** `move_cr`
- **Parametros/Clips referenciados en C#:** `Turn`

## Codigo C# exacto
```csharp
	private IEnumerator move_cr()
	{
		float sizeX = sprite.bounds.size.x;
		float sizeY = sprite.bounds.size.y;
		float left = -640f + sizeX / 2f;
		float right = 640f - sizeX / 2f;
		float down = (float)Level.Current.Ground + sizeY / 3f;
		float t = 0f;
		float time = properties.tinyRunTime;
		EaseUtils.EaseType ease = EaseUtils.EaseType.linear;
		float speed = 600f;
		float acceleration = 10f;
		Vector3 endPos = Vector3.zero;
		endPos = ((!goingRight) ? new Vector3(left, down) : new Vector3(right, down));
		while (base.transform.position != endPos)
		{
			base.transform.position = Vector3.MoveTowards(base.transform.position, endPos, speed * (float)CupheadTime.Delta);
			speed += acceleration;
			yield return null;
		}
		float start = 0f;
		float end = 0f;
		sprite.sortingLayerName = SpriteLayer.Projectiles.ToString();
		if (goingRight)
		{
			start = base.transform.position.x;
			end = right;
		}
		else
		{
			start = base.transform.position.x;
			end = left;
		}
		time = 0f;
		while (true)
		{
			t = 0f;
			while (t < time)
			{
				if (!melted)
				{
					float value = t / time;
					base.transform.SetPosition(EaseUtils.Ease(ease, start, end, value));
					t += (float)CupheadTime.Delta;
				}
				yield return null;
			}
			base.animator.Play("Turn");
			yield return base.animator.WaitForAnimationToEnd(this, "Turn");
			base.transform.SetScale(0f - base.transform.localScale.x, 1f, 1f);
			goingRight = !goingRight;
			if (goingRight)
			{
				start = left;
				end = right;
			}
			else
			{
				start = right;
				end = left;
			}
			time = properties.tinyRunTime;
			yield return null;
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_slime_big_slime`
- **Estado `Jump_Squish_Loop`** -> clip `anim_level_slime_big_slime_jump_squish_loop` (0.0833s, loop=True, fps=24, speed=1)
  - Sprites: 4 cuadros: lg_slime_jump_0004, lg_slime_jump_0005, lg_slime_jump_0004, lg_slime_jump_0005
- **Estado `Down_Turn`** -> clip `anim_level_slime_big_slime_jump_down_turn` (0.1250s, loop=False, fps=24, speed=1)
  - Sprites: 6 cuadros: lg_slime_air_down_turn_0001, lg_slime_air_down_turn_0002, lg_slime_air_down_turn_0003, lg_slime_air_down_turn_0001, lg_slime_air_down_turn_0002, lg_slime_air_down_turn_0003
- **Estado `Down`** -> clip `anim_level_slime_big_slime_jump_down` (0.2083s, loop=True, fps=24, speed=1)
  - Sprites: 10 cuadros: lg_slime_air_down_0001 .. lg_slime_air_down_0005
- **Estado `Up`** -> clip `anim_level_slime_big_slime_jump_up` (0.1667s, loop=True, fps=24, speed=1)
  - Sprites: 8 cuadros: lg_slime_air_up_0001 .. lg_slime_air_up_0004
- **Estado `Up_Turn`** -> clip `anim_level_slime_big_slime_jump_up_turn` (0.1250s, loop=False, fps=24, speed=1)
  - Sprites: 6 cuadros: lg_slime_air_up_turn_0001, lg_slime_air_up_turn_0002, lg_slime_air_up_turn_0003, lg_slime_air_up_turn_0001, lg_slime_air_up_turn_0002, lg_slime_air_up_turn_0003
- **Estado `Punch_Start_Turn`** -> clip `anim_level_slime_big_slime_punch_start_turn` (0.3333s, loop=False, fps=24, speed=1)
  - Eventos: 0.1250s `BigPunchAudio` -> sfx=['slime_big_punch', 'slime_big_punch_voice'], 0.2917s `PunchTurn`
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0833s:-130.0 -> 0.2500s:-220.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0833s:170.0 -> 0.2500s:190.0
  - Sprites: 16 cuadros: lg_slime_turn_punch_0001 .. lg_slime_punch_0009
- **Estado `Punch_Blink_Start_Turn`** -> clip `anim_level_slime_big_slime_punch_blink_start_turn` (1.2500s, loop=False, fps=24, speed=1)
  - Eventos: 0.2500s `PunchTurn`, 1.0833s `BigPunchAudio` -> sfx=['slime_big_punch', 'slime_big_punch_voice']
  - Collider `Shadow` `cid=212:m_Enabled`: 0.1250s:1.0 -> 0.2500s:0.0
  - Collider `<root>` `cid=58:m_Offset.x`: 0.1250s:0.0 -> 0.8750s:0.0 -> 0.9167s:0.0 -> 1.2083s:220.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.1250s:130.0 -> 1.2083s:190.0
  - Sprites: 48 cuadros: lg_slime_jump_0006 .. lg_slime_punch_0008
- **Transiciones:**
  - `Jump_Squish_Loop` -> `Punch_Blink_Start_Turn` [exit=0.0000] si StartPunchTurn(1:0) && FirstPunch(1:0)
  - `Jump_Squish_Loop` -> `Punch_Start_Turn` [exit=0.0000] si StartPunchTurn(1:0) && FirstPunch(2:0)
  - `Down_Turn` -> `Down` [exit=0.0000] si (sin condicion)
  - `Down` -> `Down_Turn` [inmediata] si Turn(1:0)
  - `Up` -> `Up_Turn` [inmediata] si Turn(1:0)
  - `Up_Turn` -> `Up` [exit=0.0000] si (sin condicion)

### Controller `animator_level_slime_small_slime`
- **Estado `Down_Turn`** -> clip `anim_level_slime_small_slime_jump_down_turn` (0.1250s, loop=False, fps=24, speed=1)
  - Sprites: 6 cuadros: slime_air_down_turn_0001, slime_air_down_turn_0002, slime_air_down_turn_0003, slime_air_down_turn_0001, slime_air_down_turn_0002, slime_air_down_turn_0003
- **Estado `Down`** -> clip `anim_level_slime_small_slime_jump_down` (0.1250s, loop=True, fps=24, speed=1)
  - Sprites: 6 cuadros: slime_air_down_0001, slime_air_down_0002, slime_air_down_0003, slime_air_down_0001, slime_air_down_0002, slime_air_down_0003
- **Estado `Up`** -> clip `anim_level_slime_small_slime_jump_up` (0.1250s, loop=True, fps=24, speed=1)
  - Sprites: 6 cuadros: slime_air_up_0001, slime_air_up_0002, slime_air_up_0003, slime_air_up_0001, slime_air_up_0002, slime_air_up_0003
- **Estado `Up_Turn`** -> clip `anim_level_slime_small_slime_jump_up_turn` (0.1250s, loop=False, fps=24, speed=1)
  - Sprites: 6 cuadros: slime_air_up_turn_0001, slime_air_up_turn_0002, slime_air_up_turn_0003, slime_air_up_turn_0001, slime_air_up_turn_0002, slime_air_up_turn_0003
- **Estado `Jump_Squish_End`** -> clip `anim_level_slime_small_slime_jump_squish_end` (0.1667s, loop=False, fps=24, speed=1)
  - Sprites: 8 cuadros: slime_jump_0006 .. slime_jump_0009
- **Estado `Punch_Start_Turn`** -> clip `anim_level_slime_small_slime_punch_start_turn` (0.6250s, loop=False, fps=24, speed=1)
  - Eventos: 0.2500s `PunchTurn`, 0.6250s `SmallStretchPunchAudio` -> sfx=['slime_small_stretch_punch']
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:0.0 -> 0.0417s:-30.0 -> 0.0833s:-50.0 -> 0.1250s:-80.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:75.0 -> 0.0417s:110.0 -> 0.1250s:70.0 -> 0.1667s:20.0
  - Collider `<root>` `cid=58:m_Radius`: 0.0000s:80.0 -> 0.1667s:130.0
  - Collider `<root>` `cid=58:m_Enabled`: 0.0000s:1.0 -> 0.2500s:0.0 -> 0.6250s:1.0
  - Sprites: 14 cuadros: slime_punch_turn_0001 .. slime_punch_0007
- **Transiciones:**
  - `Down_Turn` -> `Down` [exit=0.0000] si (sin condicion)
  - `Down` -> `Down_Turn` [inmediata] si Turn(1:0)
  - `Up` -> `Up_Turn` [inmediata] si Turn(1:0)
  - `Up_Turn` -> `Up` [exit=0.0000] si (sin condicion)
  - `Jump_Squish_End` -> `Punch_Start_Turn` [exit=0.0000] si StartPunchTurn(1:0)
  - `Jump_Squish_End` -> `Up` [exit=0.0000] si (sin condicion)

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
- **Transiciones:**
  - `Move_Left_Start` -> `Move_Left` [exit=0.0000] si (sin condicion)
  - `Move_Right_Start` -> `Move_Right` [exit=0.0000] si (sin condicion)
