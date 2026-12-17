# Accion 30: `SlimeLevelTinySlime.OnDamageTaken`

- **Archivo C#:** `SlimeLevelTinySlime.cs` (linea 68, base `AbstractCollidableObject`)
- **Metodos incluidos:** `OnDamageTaken`

## Codigo C# exacto
```csharp
	private void OnDamageTaken(DamageDealer.DamageInfo info)
	{
		Health -= info.damage;
		if (Health < 0f && !melted)
		{
			Melt();
		}
	}
```
