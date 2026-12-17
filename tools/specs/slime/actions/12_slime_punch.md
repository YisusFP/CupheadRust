# Accion 12: `SlimeLevelSlime.Punch`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 322, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `Punch`, `punch_cr`
- **Parametros/Clips referenciados en C#:** `Continue`, `FirstPunch`, `Jump_Squish_Loop`, `Punch_End`, `Punch_Hold`, `Punch_Pre_Hold`

## Codigo C# exacto
```csharp
	private IEnumerator Punch()
	{
		if (playerToPunch == null || playerToPunch.IsDead)
		{
			playerToPunch = PlayerManager.GetNext();
		}
		punchDirection = ((playerToPunch.transform.position.x > base.transform.position.x) ? Direction.Right : Direction.Left);
		if (!isBig)
		{
			base.animator.SetTrigger("Continue");
			yield return base.animator.WaitForAnimationToEnd(this, "Jump_Squish_Loop");
		}
		StartPunch();
	}

	private IEnumerator punch_cr()
	{
		yield return CupheadTime.WaitForSeconds(this, 0f);
		bool turn = punchDirection != facingDirection;
		base.animator.SetTrigger((!turn) ? "StartPunch" : "StartPunchTurn");
		yield return base.animator.WaitForAnimationToStart(this, "Punch_Pre_Hold");
		yield return CupheadTime.WaitForSeconds(this, CurrentPropertyState.punch.preHold);
		base.animator.SetTrigger("Continue");
		yield return base.animator.WaitForAnimationToStart(this, "Punch_Hold");
		yield return CupheadTime.WaitForSeconds(this, CurrentPropertyState.punch.mainHold);
		base.animator.SetTrigger("Continue");
		yield return base.animator.WaitForAnimationToStart(this, "Punch_End");
		BigPunchPlaying = false;
		StartJump();
		if (isBig)
		{
			base.animator.SetBool("FirstPunch", false);
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_slime_big_slime`
- **Estado `Jump_Squish_Loop`** -> clip `anim_level_slime_big_slime_jump_squish_loop` (0.0833s, loop=True, fps=24, speed=1)
  - Sprites: 4 cuadros: lg_slime_jump_0004, lg_slime_jump_0005, lg_slime_jump_0004, lg_slime_jump_0005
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
- **Estado `Punch_Pre_Hold`** -> clip `anim_level_slime_big_slime_punch_pre_hold` (0.1667s, loop=True, fps=12, speed=1)
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:240.0 -> 0.0833s:240.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:190.0 -> 0.0833s:190.0
  - Sprites: 1 cuadros: lg_slime_punch_0009
- **Estado `Punch`** -> clip `anim_level_slime_big_slime_punch` (0.2917s, loop=False, fps=24, speed=1)
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:220.0 -> 0.0833s:170.0 -> 0.2083s:-500.0 -> 0.2500s:-530.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:190.0 -> 0.2083s:170.0
  - Collider `<root>` `cid=58:m_Radius`: 0.0000s:80.0 -> 0.2083s:110.0
  - Collider `<root>` `cid=61:m_Offset.y`: 0.0000s:0.0 -> 0.1667s:161.65527 -> 0.2083s:166.48083
  - Collider `<root>` `cid=61:m_Size.y`: 0.0000s:1.0 -> 0.1667s:63.73474 -> 0.2083s:54.08362
  - Collider `<root>` `cid=61:m_Offset.x`: 0.0000s:0.0 -> 0.1667s:-107.36487 -> 0.2083s:-205.07898 -> 0.2500s:-217.14246
  - Collider `<root>` `cid=61:m_Size.x`: 0.0000s:1.0 -> 0.1667s:215.72983 -> 0.2083s:411.15796 -> 0.2500s:435.28473
  - Sprites: 14 cuadros: lg_slime_punch_0010 .. lg_slime_punch_0016
- **Estado `Punch_Hold`** -> clip `anim_level_slime_big_slime_punch_hold` (0.0833s, loop=True, fps=24, speed=1)
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:-550.0 -> 0.0417s:-550.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:180.0 -> 0.0417s:180.0
  - Collider `<root>` `cid=58:m_Radius`: 0.0000s:110.0 -> 0.0417s:110.0
  - Collider `<root>` `cid=61:m_Offset.y`: 0.0000s:174.92535 -> 0.0417s:174.92535
  - Collider `<root>` `cid=61:m_Size.y`: 0.0000s:42.02014 -> 0.0417s:42.02014
  - Collider `<root>` `cid=61:m_Offset.x`: 0.0000s:-284.8853 -> 0.0417s:-284.8853
  - Collider `<root>` `cid=61:m_Size.x`: 0.0000s:329.481 -> 0.0417s:329.481
  - Sprites: 4 cuadros: lg_slime_punch_0017, lg_slime_punch_0018, lg_slime_punch_0017, lg_slime_punch_0018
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
  - `Jump_Squish_Loop` -> `Jump_Squish_End` [exit=0.0000] si Continue(1:0)
  - `Jump_Squish_Loop` -> `Punch_Blink_Start_Turn` [exit=0.0000] si StartPunchTurn(1:0) && FirstPunch(1:0)
  - `Jump_Squish_Loop` -> `Punch_Blink_Start` [exit=0.0000] si StartPunch(1:0) && FirstPunch(1:0)
  - `Jump_Squish_Loop` -> `Punch_Start` [exit=0.0000] si StartPunch(1:0) && FirstPunch(2:0)
  - `Jump_Squish_Loop` -> `Punch_Start_Turn` [exit=0.0000] si StartPunchTurn(1:0) && FirstPunch(2:0)
  - `Jump_Squish_Start` -> `Jump_Squish_Loop` [exit=0.0000] si (sin condicion)
  - `Punch_Start` -> `Punch_Pre_Hold` [exit=0.0000] si (sin condicion)
  - `Punch_Start_Turn` -> `Punch_Pre_Hold` [inmediata] si Continue(1:0)
  - `Punch_Pre_Hold` -> `Punch` [inmediata] si Continue(1:0)
  - `Punch` -> `Punch_Hold` [exit=0.0000] si (sin condicion)
  - `Punch_Hold` -> `Punch_End` [inmediata] si Continue(1:0)
  - `Punch_End` -> `Jump_Squish_Start` [exit=0.0000] si Jump(1:0)
  - `Punch_Blink_Start` -> `Punch_Pre_Hold` [exit=0.9000] si (sin condicion)
  - `Punch_Blink_Start_Turn` -> `Punch_Pre_Hold` [exit=0.0000] si Continue(1:0)

### Controller `animator_level_slime_small_slime`
- **Estado `Jump_Squish_Loop`** -> clip `anim_level_slime_small_slime_jump_squish_loop` (0.0833s, loop=True, fps=24, speed=1)
  - Sprites: 4 cuadros: slime_jump_0004, slime_jump_0005, slime_jump_0004, slime_jump_0005
- **Estado `Jump_Squish_Start`** -> clip `anim_level_slime_small_slime_jump_squish_start` (0.1250s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `SmallLandAudio` -> sfx=['slime_small_land']
  - Sprites: 6 cuadros: slime_jump_0001, slime_jump_0002, slime_jump_0003, slime_jump_0001, slime_jump_0002, slime_jump_0003
- **Estado `Jump_Squish_End`** -> clip `anim_level_slime_small_slime_jump_squish_end` (0.1667s, loop=False, fps=24, speed=1)
  - Sprites: 8 cuadros: slime_jump_0006 .. slime_jump_0009
- **Estado `Punch_Start`** -> clip `anim_level_slime_small_slime_punch_start` (0.2500s, loop=False, fps=24, speed=1)
  - Eventos: 0.2083s `SmallStretchPunchAudio` -> sfx=['slime_small_stretch_punch']
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:0.0 -> 0.0417s:30.0 -> 0.0833s:80.0 -> 0.1667s:110.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:75.0 -> 0.0417s:90.0 -> 0.0833s:110.0 -> 0.1667s:20.0
  - Collider `<root>` `cid=58:m_Radius`: 0.0000s:80.0 -> 0.1667s:120.0
  - Sprites: 12 cuadros: slime_punch_0001 .. slime_punch_0006
- **Estado `Punch_Start_Turn`** -> clip `anim_level_slime_small_slime_punch_start_turn` (0.6250s, loop=False, fps=24, speed=1)
  - Eventos: 0.2500s `PunchTurn`, 0.6250s `SmallStretchPunchAudio` -> sfx=['slime_small_stretch_punch']
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:0.0 -> 0.0417s:-30.0 -> 0.0833s:-50.0 -> 0.1250s:-80.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:75.0 -> 0.0417s:110.0 -> 0.1250s:70.0 -> 0.1667s:20.0
  - Collider `<root>` `cid=58:m_Radius`: 0.0000s:80.0 -> 0.1667s:130.0
  - Collider `<root>` `cid=58:m_Enabled`: 0.0000s:1.0 -> 0.2500s:0.0 -> 0.6250s:1.0
  - Sprites: 14 cuadros: slime_punch_turn_0001 .. slime_punch_0007
- **Estado `Punch_Pre_Hold`** -> clip `anim_level_slime_small_slime_punch_pre_hold` (0.0833s, loop=True, fps=24, speed=1)
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:110.0 -> 0.0417s:110.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:20.0 -> 0.0417s:20.0
  - Collider `<root>` `cid=58:m_Radius`: 0.0000s:120.0 -> 0.0417s:120.0
  - Sprites: 1 cuadros: slime_punch_0007
- **Estado `Punch`** -> clip `anim_level_slime_small_slime_punch` (0.0833s, loop=False, fps=24, speed=1)
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:100.0 -> 0.0417s:-100.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:160.0 -> 0.0417s:220.0
  - Collider `<root>` `cid=58:m_Radius`: 0.0000s:110.0 -> 0.0417s:130.0
  - Collider `ArmCollider` `cid=61:m_Offset.x`: 0.0000s:19.302246 -> 0.0417s:19.30198
  - Collider `ArmCollider` `cid=61:m_Offset.y`: 0.0000s:66.3515 -> 0.0417s:128.15268
  - Collider `ArmCollider` `cid=61:m_Size.y`: 0.0000s:133.703 -> 0.0417s:257.30518
  - Collider `ArmCollider` `cid=61:m_Size.x`: 0.0000s:39.604553 -> 0.0417s:39.604553
  - Sprites: 4 cuadros: slime_punch_0008, slime_punch_0009, slime_punch_0008, slime_punch_0009
- **Estado `Punch_Hold`** -> clip `anim_level_slime_small_slime_punch_hold` (0.0833s, loop=True, fps=24, speed=1)
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:-390.0 -> 0.0417s:-390.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:210.0 -> 0.0417s:210.0
  - Collider `<root>` `cid=58:m_Radius`: 0.0000s:170.0 -> 0.0417s:170.0
  - Collider `ArmCollider` `cid=61:m_Offset.x`: 0.0000s:28.182232 -> 0.0417s:28.182232
  - Collider `ArmCollider` `cid=61:m_Size.x`: 0.0000s:65.01773 -> 0.0417s:65.01773
  - Collider `ArmCollider` `cid=61:m_Offset.y`: 0.0000s:154.41798 -> 0.0417s:154.41798
  - Collider `ArmCollider` `cid=61:m_Size.y`: 0.0000s:309.83615 -> 0.0417s:309.83615
  - Sprites: 4 cuadros: slime_punch_0010, slime_punch_0011, slime_punch_0010, slime_punch_0011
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
  - `Jump_Squish_Loop` -> `Jump_Squish_End` [exit=0.0000] si Continue(1:0)
  - `Jump_Squish_Start` -> `Jump_Squish_Loop` [exit=0.0000] si (sin condicion)
  - `Jump_Squish_End` -> `Punch_Start` [exit=0.0000] si StartPunch(1:0)
  - `Jump_Squish_End` -> `Punch_Start_Turn` [exit=0.0000] si StartPunchTurn(1:0)
  - `Punch_Start` -> `Punch_Pre_Hold` [exit=1.0000] si (sin condicion)
  - `Punch_Start_Turn` -> `Punch_Pre_Hold` [exit=1.0000] si Continue(1:0)
  - `Punch_Pre_Hold` -> `Punch` [inmediata] si Continue(1:0)
  - `Punch` -> `Punch_Hold` [exit=0.0000] si (sin condicion)
  - `Punch_Hold` -> `Punch_End` [inmediata] si Continue(1:0)
  - `Punch_End` -> `Jump_Squish_Start` [exit=0.0000] si Jump(1:0)
