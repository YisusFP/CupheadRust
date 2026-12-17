# Accion 46: `BaronessLevelCastle.OnDamageTaken`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 192, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `OnDamageTaken`

## Codigo C# exacto
```csharp
	private void OnDamageTaken(DamageDealer.DamageInfo info)
	{
		base.properties.DealDamage(info.damage);
		if (base.properties.CurrentHealth <= 0f && state != State.Dead)
		{
			state = State.Dead;
			StartDeath();
		}
	}
```
