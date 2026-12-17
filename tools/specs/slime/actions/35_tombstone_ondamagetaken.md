# Accion 35: `SlimeLevelTombstone.OnDamageTaken`

- **Archivo C#:** `SlimeLevelTombstone.cs` (linea 102, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `OnDamageTaken`

## Codigo C# exacto
```csharp
	private void OnDamageTaken(DamageDealer.DamageInfo info)
	{
		base.properties.DealDamage(info.damage);
	}
```
