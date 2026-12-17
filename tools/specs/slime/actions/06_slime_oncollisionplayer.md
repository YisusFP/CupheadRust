# Accion 06: `SlimeLevelSlime.OnCollisionPlayer`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 136, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `OnCollisionPlayer`

## Codigo C# exacto
```csharp
	protected override void OnCollisionPlayer(GameObject hit, CollisionPhase phase)
	{
		base.OnCollisionPlayer(hit, phase);
		if (phase != CollisionPhase.Exit)
		{
			damageDealer.DealDamage(hit);
		}
	}
```
