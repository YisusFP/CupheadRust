# Accion 23: `SlimeLevelSlime.Die`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 459, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `Die`
- **Parametros/Clips referenciados en C#:** `AirDeath`, `EarlyKnockout`, `GroundDeath`

## Codigo C# exacto
```csharp
	private void Die(bool earlyKnockout)
	{
		StopAllCoroutines();
		state = State.Dying;
		base.animator.ResetTrigger("Continue");
		if (earlyKnockout)
		{
			base.animator.SetTrigger("EarlyKnockout");
			if (Level.Current.mode == Level.Mode.Easy)
			{
				base.properties.WinInstantly();
			}
			else
			{
				base.properties.DealDamageToNextNamedState();
			}
		}
		else if (inAir)
		{
			base.animator.SetTrigger("AirDeath");
			StartCoroutine(airDeath_cr());
		}
		else
		{
			base.animator.SetTrigger("GroundDeath");
		}
	}
```
