# Accion 171: `BaronessLevelJellybeans.jump_cr`

- **Archivo C#:** `BaronessLevelJellybeans.cs` (linea 161, base `AbstractProjectile`)
- **Metodos incluidos:** `jump_cr`
- **Parametros/Clips referenciados en C#:** `Jellybean_Jump_Antic`, `Jellybean_Jump_Land`, `Land`

## Codigo C# exacto
```csharp
	private IEnumerator jump_cr()
	{
		YieldInstruction wait = new WaitForFixedUpdate();
		velocity = properties.jumpSpeed;
		float decrement = 1f;
		Vector3 pos = base.transform.position;
		bool jumping = true;
		bool landing = false;
		base.animator.Play("Jellybean_Jump_Antic");
		yield return base.animator.WaitForAnimationToEnd(this, "Jellybean_Jump_Antic");
		while (jumping)
		{
			base.transform.AddPosition(0f, velocity * CupheadTime.FixedDelta * hitPauseCoefficient());
			if (base.transform.position.y >= properties.heightDefault + properties.jumpHeight.RandomFloat())
			{
				velocity -= decrement;
				if (!landing)
				{
					velocity = 0f - velocity;
					base.animator.SetTrigger("Land");
					landing = true;
				}
			}
			if (base.transform.position.y <= originalPos.y)
			{
				if (base.animator.GetCurrentAnimatorStateInfo(0).IsName("Jellybean_Jump_Land"))
				{
					yield return base.animator.WaitForAnimationToEnd(this, "Jellybean_Jump_Land");
				}
				jumping = false;
			}
			yield return wait;
		}
		StartCoroutine(timer_cr());
		pos.y = originalPos.y;
		base.transform.position = pos;
		state = State.Run;
		yield return null;
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_green_jellybean`
- **Estado `Jellybean_Run`** -> clip `anim_level_baroness_green_jellybean_run` (0.2917s, loop=True, fps=24, speed=1)
  - Sprites: 14 cuadros: jellybean_run_0001 .. jellybean_run_0007
- **Estado `Jellybean_Jump`** -> clip `anim_level_baroness_green_jellybean_jump` (0.2500s, loop=False, fps=24, speed=1)
  - Collider `<root>` `cid=61:m_Offset.y`: 0.0000s:-7.8 -> 0.2083s:0.4
  - Sprites: 12 cuadros: jellybean_jump_0001 .. jellybean_jump_0006
- **Estado `Jellybean_Jump_Up`** -> clip `anim_level_baroness_green_jellybean_jump_up_loop` (0.3333s, loop=True, fps=24, speed=1)
  - Collider `<root>` `cid=61:m_Offset.y`: 0.0000s:1.7 -> 0.2917s:1.7
  - Sprites: 16 cuadros: jellybean_jump_0007 .. jellybean_jump_0008
- **Estado `Jellybean_Jump_Land`** -> clip `anim_level_baroness_green_jellybean_jump_land` (0.1667s, loop=False, fps=24, speed=1)
  - Collider `<root>` `cid=61:m_Offset.y`: 0.0000s:0.2 -> 0.1250s:-52.6
  - Sprites: 8 cuadros: jellybean_land_0001 .. jellybean_land_0004
- **Estado `Jellybean_Jump_Antic`** -> clip `anim_level_baroness_green_jellybean_jump_antic` (0.2500s, loop=False, fps=24, speed=1)
  - Sprites: 12 cuadros: jellybean_jump_antic_0001 .. jellybean_jump_antic_0007
- **Transiciones:**
  - `Jellybean_Jump` -> `Jellybean_Jump_Up` [exit=1.0000] si (sin condicion)
  - `Jellybean_Jump_Up` -> `Jellybean_Jump_Land` [inmediata] si Land(1:0)
  - `Jellybean_Jump_Land` -> `Jellybean_Run` [exit=1.0000] si (sin condicion)
  - `Jellybean_Jump_Antic` -> `Jellybean_Jump` [exit=1.0000] si (sin condicion)

### Controller `animator_level_baroness_pink_jellybean`
- **Estado `Jellybean_Run`** -> clip `anim_level_baroness_pink_jellybean_run` (0.2917s, loop=True, fps=24, speed=1)
  - Sprites: 14 cuadros: pink_jellybean_run_0001 .. pink_jellybean_run_0007
- **Estado `Jellybean_Jump`** -> clip `anim_level_baroness_pink_jellybean_jump` (0.2500s, loop=False, fps=24, speed=1)
  - Sprites: 12 cuadros: pink_jellybean_jump_0001 .. pink_jellybean_jump_0006
- **Estado `Jellybean_Jump_Up`** -> clip `anim_level_baroness_pink_jellybean_jump_up_loop` (0.3333s, loop=True, fps=24, speed=1)
  - Sprites: 16 cuadros: pink_jellybean_jump_0007 .. pink_jellybean_jump_0008
- **Estado `Jellybean_Jump_Land`** -> clip `anim_level_baroness_pink_jellybean_jump_land` (0.1667s, loop=False, fps=24, speed=1)
  - Sprites: 8 cuadros: pink_jellybean_land_0001 .. pink_jellybean_land_0004
- **Estado `Jellybean_Jump_Antic`** -> clip `anim_level_baroness_pink_jellybean_jump_antic` (0.2917s, loop=False, fps=24, speed=1)
  - Sprites: 14 cuadros: pink_jellybean_jump_antic_0001 .. pink_jellybean_jump_antic_0007
- **Transiciones:**
  - `Jellybean_Jump` -> `Jellybean_Jump_Up` [exit=1.0000] si (sin condicion)
  - `Jellybean_Jump_Up` -> `Jellybean_Jump_Land` [inmediata] si Land(1:0)
  - `Jellybean_Jump_Land` -> `Jellybean_Run` [exit=1.0000] si (sin condicion)
  - `Jellybean_Jump_Antic` -> `Jellybean_Jump` [exit=1.0000] si (sin condicion)
