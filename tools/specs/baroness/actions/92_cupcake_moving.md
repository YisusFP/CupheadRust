# Accion 92: `BaronessLevelCupcake.moving_cr`

- **Archivo C#:** `BaronessLevelCupcake.cs` (linea 125, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `moving_cr`
- **Parametros/Clips referenciados en C#:** `Continue`, `Slam_Curl`, `Slam_Start`

## Codigo C# exacto
```csharp
	private IEnumerator moving_cr()
	{
		YieldInstruction wait = new WaitForFixedUpdate();
		bool curlAni = false;
		bool flatAni = false;
		while (true)
		{
			if (!isGoingDown)
			{
				if (flatAni)
				{
					StartCoroutine(select_x_speed_cr());
					yield return CupheadTime.WaitForSeconds(this, properties.hold);
					base.animator.SetTrigger("Continue");
					yield return base.animator.WaitForAnimationToEnd(this, "Slam_Start");
					flatAni = false;
				}
				GoingUp();
				curlAni = true;
			}
			else
			{
				if (curlAni)
				{
					yield return base.animator.WaitForAnimationToEnd(this, "Slam_Curl");
					curlAni = false;
				}
				GoingDown();
				flatAni = true;
			}
			yield return wait;
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_cupcake`
- **Estado `Slam_Start`** -> clip `anim_level_baroness_cupcake_slam_start` (0.1250s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `SetLaunchOffset`
  - Collider `BoxCollider` `cid=61:m_Size.x`: 0.0000s:78.68 -> 0.0417s:78.68 -> 0.0833s:69.16
  - Collider `BoxCollider` `cid=61:m_Size.y`: 0.0000s:314.0 -> 0.0417s:314.0 -> 0.0833s:387.8
  - Collider `BoxCollider` `localPosition`: 0.0000s:(-58,126) -> 0.0417s:(-58,126) -> 0.0833s:(-86,166)
  - Collider `DeathRoot` `localPosition`: 0.0000s:(-46,118) -> 0.0833s:(-46,118)
  - Sprites: 4 cuadros: cupcake_slam_0030, cupcake_slam_0031, cupcake_slam_0030, cupcake_slam_0031
- **Estado `Slam_Up`** -> clip `anim_level_baroness_cupcake_slam_up` (0.3333s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `SoundCupcakeJump`
  - Collider `BoxCollider` `cid=61:m_Size.y`: 0.0000s:351.17 -> 0.0833s:351.17 -> 0.1250s:351.17 -> 0.1667s:351.17 -> 0.2083s:205.98 -> 0.2500s:167.4
  - Collider `BoxCollider` `cid=61:m_Offset.y`: 0.0000s:0.0 -> 0.0833s:0.0 -> 0.1250s:0.0 -> 0.1667s:0.0 -> 0.2083s:52.9 -> 0.2500s:83.3
  - Collider `BoxCollider` `cid=61:m_Size.x`: 0.0000s:89.0 -> 0.2917s:89.0
  - Collider `BoxCollider` `localPosition`: 0.0000s:(-83,169) -> 0.0833s:(-83,169) -> 0.1250s:(-95,159) -> 0.1667s:(-95,159)
  - Sprites: 10 cuadros: cupcake_slam_0032 .. cupcake_slam_0036
- **Estado `Slam_Curl`** -> clip `anim_level_baroness_cupcake_slam_curl` (0.6667s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `SoundCupcakeSpin`
  - Collider `BoxCollider` `cid=61:m_Size.x`: 0.0000s:120.8 -> 0.1250s:133.05
  - Collider `BoxCollider` `cid=61:m_Size.y`: 0.0000s:145.92 -> 0.1250s:109.43
  - Collider `BoxCollider` `cid=61:m_Offset.y`: 0.0000s:0.0 -> 0.1250s:-24.2 -> 0.4583s:-10.3 -> 0.5417s:-12.54 -> 0.6250s:-47.3
  - Collider `BoxCollider` `cid=61:m_Offset.x`: 0.0000s:0.0 -> 0.1250s:-13.21 -> 0.4583s:10.3 -> 0.6250s:12.4
  - Collider `BoxCollider` `localPosition`: 0.0000s:(-165,238) -> 0.6250s:(-165,238)
  - Sprites: 32 cuadros: cupcake_slam_0001 .. cupcake_slam_0016
- **Estado `Slam_Fall`** -> clip `anim_level_baroness_cupcake_slam_fall` (0.2083s, loop=False, fps=24, speed=1)
  - Collider `BoxCollider` `cid=61:m_Size.x`: 0.0000s:109.1 -> 0.1667s:70.8
  - Collider `BoxCollider` `cid=61:m_Size.y`: 0.0000s:135.2 -> 0.1667s:178.29
  - Collider `BoxCollider` `cid=61:m_Offset.y`: 0.0000s:-12.0 -> 0.1667s:-59.5
  - Collider `BoxCollider` `cid=61:m_Offset.x`: 0.0000s:0.0 -> 0.1667s:4.2
  - Collider `DeathRoot` `localPosition`: 0.0000s:(-153,191) -> 0.1250s:(-156,133)
  - Collider `BoxCollider` `localPosition`: 0.0000s:(-156,189) -> 0.1667s:(-156,189)
  - Sprites: 10 cuadros: cupcake_slam_0017 .. cupcake_slam_0021
- **Estado `Slam_Hold`** -> clip `anim_level_baroness_cupcake_slam_hold` (0.0833s, loop=True, fps=24, speed=1)
  - Collider `BoxCollider` `cid=61:m_Size.y`: 0.0000s:110.0
  - Collider `BoxCollider` `cid=61:m_Offset.y`: 0.0000s:-70.0
  - Collider `BoxCollider` `cid=61:m_Size.x`: 0.0000s:250.0 -> 0.0417s:250.0
  - Collider `BoxCollider` `localPosition`: 0.0000s:(-152,0) -> 0.0417s:(-152,0)
  - Collider `DeathRoot` `localPosition`: 0.0000s:(-169,-102) -> 0.0417s:(-169,-102)
  - Sprites: 4 cuadros: cupcake_slam_0028, cupcake_slam_0029, cupcake_slam_0028, cupcake_slam_0029
- **Transiciones:**
  - `Slam_Start` -> `Slam_Up` [exit=1.0000] si (sin condicion)
  - `Slam_Up` -> `Slam_Curl` [exit=1.0000] si (sin condicion)
  - `Slam_Curl` -> `Slam_Fall` [exit=1.0000] si (sin condicion)
  - `Slam_Hold` -> `Slam_Start` [exit=1.0000] si Continue(1:0)
