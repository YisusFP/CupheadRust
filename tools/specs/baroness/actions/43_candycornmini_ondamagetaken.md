# Accion 43: `BaronessLevelCandyCornMini.OnDamageTaken`

- **Archivo C#:** `BaronessLevelCandyCornMini.cs` (linea 84, base `AbstractProjectile`)
- **Metodos incluidos:** `OnDamageTaken`

## Codigo C# exacto
```csharp
	private void OnDamageTaken(DamageDealer.DamageInfo info)
	{
		health -= info.damage;
		if (health < 0f)
		{
			deathEffect.Create(base.transform.position);
			Die();
		}
	}
```
