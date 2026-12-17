# Accion 29: `SlimeLevelTinySlime.OnCollisionPlayer`

- **Archivo C#:** `SlimeLevelTinySlime.cs` (linea 59, base `AbstractCollidableObject`)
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
