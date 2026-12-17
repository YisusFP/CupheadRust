# Accion 34: `SlimeLevelTombstone.OnCollisionPlayer`

- **Archivo C#:** `SlimeLevelTombstone.cs` (linea 93, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `OnCollisionPlayer`

## Codigo C# exacto
```csharp
	protected override void OnCollisionPlayer(GameObject hit, CollisionPhase phase)
	{
		base.OnCollisionPlayer(hit, phase);
		if (dealDamage && phase != CollisionPhase.Exit)
		{
			damageDealer.DealDamage(hit);
		}
	}
```
