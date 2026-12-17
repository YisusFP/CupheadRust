# Accion 136: `BaronessLevelJawbreaker.OnDamageTaken`

- **Archivo C#:** `BaronessLevelJawbreaker.cs` (linea 145, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `OnDamageTaken`

## Codigo C# exacto
```csharp
	protected override void OnDamageTaken(DamageDealer.DamageInfo info)
	{
		if (health > 0f)
		{
			base.OnDamageTaken(info);
		}
		health -= info.damage;
		if (health < 0f && state == State.Spawned)
		{
			DamageDealer.DamageInfo info2 = new DamageDealer.DamageInfo(health, info.direction, info.origin, info.damageSource);
			base.OnDamageTaken(info2);
			StartCoroutine(stopminis_cr());
			StartDeath();
		}
	}
```
