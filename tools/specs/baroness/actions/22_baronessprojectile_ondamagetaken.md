# Accion 22: `BaronessLevelBaronessProjectile.OnDamageTaken`

- **Archivo C#:** `BaronessLevelBaronessProjectile.cs` (linea 41, base `AbstractProjectile`)
- **Metodos incluidos:** `OnDamageTaken`

## Codigo C# exacto
```csharp
	private void OnDamageTaken(DamageDealer.DamageInfo info)
	{
		health -= info.damage;
		if (health < 0f)
		{
			Die();
		}
	}
```
