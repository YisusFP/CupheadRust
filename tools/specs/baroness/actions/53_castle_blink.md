# Accion 53: `BaronessLevelCastle.Blink`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 356, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `Blink`

## Codigo C# exacto
```csharp
	private void Blink()
	{
		if (blinkCounter < blinkCounterMax)
		{
			blink.enabled = false;
			blinkCounter++;
		}
		else
		{
			blink.enabled = true;
			blinkCounter = 0;
			blinkCounterMax = UnityEngine.Random.Range(4, 7);
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_blue_jawbreaker`
- **Estado `Blink`** -> clip `anim_level_baroness_blue_jawbreaker_blink` (0.3750s, loop=True, fps=24, speed=1)
  - Sprites: 12 cuadros: jawbreak_sm_blue_0004 .. jawbreak_sm_blue_0005
