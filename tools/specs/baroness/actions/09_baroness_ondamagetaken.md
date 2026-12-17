# Accion 09: `BaronessLevelBaroness.OnDamageTaken`

- **Archivo C#:** `BaronessLevelBaroness.cs` (linea 48, base `AbstractCollidableObject`)
- **Metodos incluidos:** `OnDamageTaken`

## Codigo C# exacto
```csharp
	private void OnDamageTaken(DamageDealer.DamageInfo info)
	{
		health -= info.damage;
		if (isEasyFinal)
		{
			properties.DealDamage(info.damage);
			if (properties.CurrentHealth <= 0f && isEasyFinal)
			{
				isEasyFinal = false;
			}
		}
		else if (health < 0f && !shotEnough)
		{
			shotEnough = true;
		}
	}
```
