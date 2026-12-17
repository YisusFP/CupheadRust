# Accion 27: `SlimeLevelSlime.OnDamageTaken`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 515, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `OnDamageTaken`

## Codigo C# exacto
```csharp
	private void OnDamageTaken(DamageDealer.DamageInfo info)
	{
		base.properties.DealDamage(info.damage);
	}
```
