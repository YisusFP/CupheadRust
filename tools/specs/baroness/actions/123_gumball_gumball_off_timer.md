# Accion 123: `BaronessLevelGumball.gumball_off_timer_cr`

- **Archivo C#:** `BaronessLevelGumball.cs` (linea 260, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `gumball_off_timer_cr`
- **AudioManager:** `level_baroness_gumball_shoot_loop`

## Codigo C# exacto
```csharp
	private IEnumerator gumball_off_timer_cr()
	{
		headSpark.SetActive(false);
		AudioManager.Stop("level_baroness_gumball_shoot_loop");
		state = State.Off;
		offTime = properties.gumballAttackDurationOffRange.RandomFloat();
		yield return CupheadTime.WaitForSeconds(this, offTime);
		StartCoroutine(on_cr());
		yield return null;
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_castle`
- **Estado `Teeth_Off_Open`** -> clip `None` (speed=1)
- **Estado `Off`** -> clip `None` (speed=1)

### Controller `animator_level_baroness_cupcake`
- **Estado `Off`** -> clip `None` (speed=1)

### Controller `animator_level_baroness_pink_jellybean`
- **Estado `Off`** -> clip `None` (speed=1)

### Controller `animator_level_baroness_platform`
- **Estado `Off`** -> clip `None` (speed=1)

### Controller `animator_level_baroness_the_baroness`
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Off`** -> clip `None` (speed=1)

### Controller `animator_level_baroness_waffle`
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Off`** -> clip `None` (speed=1)
