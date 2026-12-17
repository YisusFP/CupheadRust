# Accion 196: `BaronessLevelWaffle.OnDamageTaken`

- **Archivo C#:** `BaronessLevelWaffle.cs` (linea 147, base `BaronessLevelMiniBossBase`)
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
		if (health < 0f && state == State.Move)
		{
			DamageDealer.DamageInfo info2 = new DamageDealer.DamageInfo(health, info.direction, info.origin, info.damageSource);
			base.OnDamageTaken(info2);
			isDead = true;
			StartCoroutine(death_cr());
		}
	}
```
