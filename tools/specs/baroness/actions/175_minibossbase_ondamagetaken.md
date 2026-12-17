# Accion 175: `BaronessLevelMiniBossBase.OnDamageTaken`

- **Archivo C#:** `BaronessLevelMiniBossBase.cs` (linea 61, base `AbstractCollidableObject`)
- **Metodos incluidos:** `OnDamageTaken`

## Codigo C# exacto
```csharp
	protected virtual void OnDamageTaken(DamageDealer.DamageInfo info)
	{
		if (OnDamageTakenEvent__BackingField != null)
		{
			OnDamageTakenEvent__BackingField(info.damage);
		}
	}
```
