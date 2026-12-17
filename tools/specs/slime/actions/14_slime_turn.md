# Accion 14: `SlimeLevelSlime.Turn`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 346, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `Turn`, `turn_cr`
- **Parametros/Clips referenciados en C#:** `Turn`

## Codigo C# exacto
```csharp
	private void Turn()
	{
		base.animator.SetTrigger("Turn");
		StartCoroutine(turn_cr());
	}

	private IEnumerator turn_cr()
	{
		int upTurn = Animator.StringToHash(base.animator.GetLayerName(0) + ".Up_Turn");
		int downTurn = Animator.StringToHash(base.animator.GetLayerName(0) + ".Down_Turn");
		int startSquish = Animator.StringToHash(base.animator.GetLayerName(0) + ".Jump_Squish_Start");
		while (base.animator.GetCurrentAnimatorStateInfo(0).fullPathHash != upTurn && base.animator.GetCurrentAnimatorStateInfo(0).fullPathHash != downTurn && base.animator.GetCurrentAnimatorStateInfo(0).fullPathHash != startSquish)
		{
			yield return new WaitForEndOfFrame();
		}
		while (base.animator.GetCurrentAnimatorStateInfo(0).fullPathHash == upTurn || base.animator.GetCurrentAnimatorStateInfo(0).fullPathHash == downTurn)
		{
			yield return new WaitForEndOfFrame();
		}
		facingDirection = ((facingDirection == Direction.Left) ? Direction.Right : Direction.Left);
		base.transform.SetScale((facingDirection != Direction.Right) ? 1 : (-1));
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
- **Estado `Turn_Left_To_Right`** -> clip `anim_level_slime_tombstone_turn_left_to_right` (0.2917s, loop=False, fps=24, speed=1)
  - Sprites: 14 cuadros: slime_tomb_lt_trans_0003 .. slime_tomb_rt_trans_0003
- **Estado `Turn_Right_To_Left`** -> clip `anim_level_slime_tombstone_turn_right_to_left` (0.2917s, loop=False, fps=24, speed=1)
  - Sprites: 14 cuadros: slime_tomb_rt_trans_0003 .. slime_tomb_lt_trans_0003
