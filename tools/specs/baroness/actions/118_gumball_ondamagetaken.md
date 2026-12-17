# Accion 118: `BaronessLevelGumball.OnDamageTaken`

- **Archivo C#:** `BaronessLevelGumball.cs` (linea 135, base `BaronessLevelMiniBossBase`)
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
		if (health < 0f && state != State.Dying)
		{
			DamageDealer.DamageInfo info2 = new DamageDealer.DamageInfo(health, info.direction, info.origin, info.damageSource);
			base.OnDamageTaken(info2);
			state = State.Dying;
			StartCoroutine(death_cr());
		}
	}
```
